#include "dungeon.hpp"

#include "game_constants.hpp"

#include <random>
#include <stdexcept>
#include <utility>
#include <vector>

namespace dnd
{

namespace
{

std::size_t BossRoomIndex(int roomCount)
{
    if (roomCount < MIN_ROOM_COUNT || roomCount > MAX_ROOM_COUNT)
    {
        throw std::invalid_argument{ "Количество комнат должно быть от 2 до 35" };
    }
    return static_cast<std::size_t>(roomCount - 1);
}

template <typename Value>
constexpr bool IsWithinBounds(Value value, Value upperExclusive)
{
    return value >= Value{ 0 } && value < upperExclusive;
}

}

Dungeon::Dungeon(int roomCount)
    : Dungeon{
        roomCount,
        MONSTER_SPAWN_PERCENT,
        100,
        std::random_device{}()
    }
{
}

Dungeon::Dungeon(int roomCount, std::mt19937::result_type seed)
    : Dungeon{ roomCount, MONSTER_SPAWN_PERCENT, 100, seed }
{
}

Dungeon::Dungeon(int roomCount, int monsterSpawnPercent, int enemyStatPercent)
    : Dungeon{
        roomCount,
        monsterSpawnPercent,
        enemyStatPercent,
        std::random_device{}()
    }
{
}

Dungeon::Dungeon(
    int roomCount,
    int monsterSpawnPercent,
    int enemyStatPercent,
    std::mt19937::result_type seed)
    : m_currentRoomId{ 0 }
    , m_bossRoomId{ BossRoomIndex(roomCount) }
    , m_shopRoomId{ 0 }
    , m_randomEngine{ seed }
    , m_roomPositions(static_cast<std::size_t>(roomCount))
    , m_monsterSpawnPercent{ monsterSpawnPercent }
    , m_enemyStatPercent{ enemyStatPercent }
{
    if (monsterSpawnPercent < 0 || monsterSpawnPercent > 100)
    {
        throw std::invalid_argument{ "Шанс появления монстра должен быть от 0 до 100%" };
    }
    if (enemyStatPercent < 100 || enemyStatPercent > 200)
    {
        throw std::invalid_argument{
            "Множитель характеристик монстров должен быть от 100 до 200%"
        };
    }

    m_rooms.reserve(static_cast<std::size_t>(roomCount));
    for (int id = 0; id < roomCount; ++id)
    {
        const bool isBossRoom = static_cast<std::size_t>(id) == m_bossRoomId;
        m_rooms.push_back(std::make_unique<Room>(static_cast<std::size_t>(id), isBossRoom));
    }

    GenerateConnections();
    if (m_bossRoomId > 0)
    {
        std::uniform_int_distribution<std::size_t> shopDistribution{
            0, m_bossRoomId - 1
        };
        m_shopRoomId = shopDistribution(m_randomEngine);
    }
    m_rooms[m_shopRoomId]->SetShop(true);
    if (m_bossRoomId > 2 && m_enemyStatPercent >= 110)
    {
        std::uniform_int_distribution<std::size_t> miniBossDistribution{
            1, m_bossRoomId - 1
        };
        std::size_t miniBossRoomId = miniBossDistribution(m_randomEngine);
        if (miniBossRoomId == m_shopRoomId)
        {
            miniBossRoomId = miniBossRoomId == m_bossRoomId - 1
                ? 1
                : miniBossRoomId + 1;
        }
        m_rooms[miniBossRoomId]->SetMonster(
            std::make_unique<MiniBoss>(m_enemyStatPercent));
    }
    m_rooms[m_bossRoomId]->SetMonster(
        std::make_unique<DungeonBoss>(m_enemyStatPercent));
    m_rooms.front()->MarkVisited();
}

Room& Dungeon::GetCurrentRoom()
{
    return *m_rooms[m_currentRoomId];
}

const Room& Dungeon::GetCurrentRoom() const
{
    return *m_rooms[m_currentRoomId];
}

const Room& Dungeon::GetRoom(std::size_t roomId) const
{
    return *m_rooms.at(roomId);
}

RoomPosition Dungeon::GetRoomPosition(std::size_t roomId) const
{
    return m_roomPositions.at(roomId);
}

int Dungeon::GetRoomCount() const
{
    return static_cast<int>(m_rooms.size());
}

std::size_t Dungeon::GetBossRoomId() const
{
    return m_bossRoomId;
}

std::size_t Dungeon::GetShopRoomId() const
{
    return m_shopRoomId;
}

int Dungeon::GetMonsterSpawnPercent() const
{
    return m_monsterSpawnPercent;
}

int Dungeon::GetEnemyStatPercent() const
{
    return m_enemyStatPercent;
}

bool Dungeon::Move(Direction direction)
{
    Room& currentRoom = GetCurrentRoom();
    if (!currentRoom.IsInspected() || currentRoom.HasLiveMonster())
    {
        return false;
    }

    const auto nextRoomId = currentRoom.GetConnectedRoom(direction);
    if (!nextRoomId.has_value())
    {
        return false;
    }

    m_currentRoomId = *nextRoomId;
    Room& nextRoom = GetCurrentRoom();
    if (nextRoom.MarkVisited())
    {
        PopulateFirstVisit(nextRoom);
    }
    return true;
}

void Dungeon::GenerateConnections()
{
    struct ConnectionCandidate
    {
        std::size_t parentRoomId;
        Direction direction;
        RoomPosition position;
    };

    std::vector<bool> occupied(DUNGEON_GRID_COLUMNS * DUNGEON_GRID_ROWS, false);
    m_roomPositions[0] = RoomPosition{
        DUNGEON_GRID_COLUMNS / 2,
        DUNGEON_GRID_ROWS / 2
    };
    occupied[m_roomPositions[0].row * DUNGEON_GRID_COLUMNS
             + m_roomPositions[0].column] = true;

    const auto offsetFor = [](Direction direction)
    {
        switch (direction)
        {
        case Direction::eNorth:
            return GridPosition<int>{ 0, -1 };
        case Direction::eEast:
            return GridPosition<int>{ 1, 0 };
        case Direction::eSouth:
            return GridPosition<int>{ 0, 1 };
        case Direction::eWest:
            return GridPosition<int>{ -1, 0 };
        }
        return GridPosition<int>{ 0, 0 };
    };

    for (std::size_t newRoomId = 1; newRoomId < m_rooms.size(); ++newRoomId)
    {
        std::vector<ConnectionCandidate> candidates;
        for (std::size_t roomId = 0; roomId < newRoomId; ++roomId)
        {
            const RoomPosition parentPosition = m_roomPositions[roomId];
            for (const Direction direction : m_rooms[roomId]->GetFreeDirections())
            {
                const GridPosition<int> position{
                    static_cast<int>(parentPosition.column),
                    static_cast<int>(parentPosition.row)
                };
                const GridPosition<int> candidatePosition =
                    position + offsetFor(direction);
                if (!IsWithinBounds(
                        candidatePosition.column,
                        static_cast<int>(DUNGEON_GRID_COLUMNS))
                    || !IsWithinBounds(
                        candidatePosition.row,
                        static_cast<int>(DUNGEON_GRID_ROWS)))
                {
                    continue;
                }

                const RoomPosition roomPosition{
                    static_cast<std::size_t>(candidatePosition.column),
                    static_cast<std::size_t>(candidatePosition.row)
                };
                if (!occupied[
                        roomPosition.row * DUNGEON_GRID_COLUMNS
                        + roomPosition.column])
                {
                    candidates.push_back({ roomId, direction, roomPosition });
                }
            }
        }

        if (candidates.empty())
        {
            throw std::logic_error{ "Не удалось разместить комнату на карте подземелья" };
        }

        std::uniform_int_distribution<std::size_t> candidateDistribution{
            0, candidates.size() - 1
        };
        const ConnectionCandidate& candidate =
            candidates[candidateDistribution(m_randomEngine)];
        const Direction direction =
            ConnectRooms(candidate.parentRoomId, newRoomId, candidate.direction);
        m_roomPositions[newRoomId] = candidate.position;
        occupied[candidate.position.row * DUNGEON_GRID_COLUMNS
                 + candidate.position.column] = true;

        if (newRoomId == m_bossRoomId)
        {
            m_rooms[candidate.parentRoomId]->SetBossDirection(direction);
        }
    }
}

Direction Dungeon::ConnectRooms(
    std::size_t firstRoomId,
    std::size_t secondRoomId,
    Direction direction)
{
    m_rooms[firstRoomId]->Connect(direction, secondRoomId);
    m_rooms[secondRoomId]->Connect(Opposite(direction), firstRoomId);
    return direction;
}

void Dungeon::PopulateFirstVisit(Room& room)
{
    if (room.IsBossRoom() || room.GetId() == 0)
    {
        return;
    }

    std::uniform_int_distribution<int> spawnDistribution{ 1, 100 };
    if (spawnDistribution(m_randomEngine) <= m_monsterSpawnPercent)
    {
        room.SetMonster(CreateRandomMonster(m_randomEngine, m_enemyStatPercent));
    }
}

}
