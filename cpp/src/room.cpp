#include "room.hpp"

#include <array>
#include <utility>

namespace dnd
{

namespace
{
constexpr std::array<Direction, 4> DIRECTIONS{
    Direction::eNorth,
    Direction::eEast,
    Direction::eSouth,
    Direction::eWest
};

std::size_t DirectionIndex(Direction direction)
{
    return static_cast<std::size_t>(direction);
}
}

Direction Opposite(Direction direction)
{
    switch (direction)
    {
    case Direction::eNorth:
        return Direction::eSouth;
    case Direction::eEast:
        return Direction::eWest;
    case Direction::eSouth:
        return Direction::eNorth;
    case Direction::eWest:
        return Direction::eEast;
    }
    return Direction::eNorth;
}

std::string_view DirectionName(Direction direction)
{
    switch (direction)
    {
    case Direction::eNorth:
        return "вверх";
    case Direction::eEast:
        return "направо";
    case Direction::eSouth:
        return "вниз";
    case Direction::eWest:
        return "налево";
    }
    return "неизвестно";
}

Room::Room(std::size_t id, bool isBossRoom)
    : m_id{ id }
    , m_isBossRoom{ isBossRoom }
{
}

std::size_t Room::GetId() const
{
    return m_id;
}

bool Room::IsBossRoom() const
{
    return m_isBossRoom;
}

bool Room::IsVisited() const
{
    return m_isVisited;
}

bool Room::IsInspected() const
{
    return m_isInspected;
}

bool Room::IsShop() const
{
    return m_isShop;
}

bool Room::HasLiveMonster() const
{
    return m_monster != nullptr && m_monster->IsAlive();
}

Monster* Room::GetMonster()
{
    return m_monster.get();
}

const Monster* Room::GetMonster() const
{
    return m_monster.get();
}

std::optional<Direction> Room::GetBossDirection() const
{
    return m_bossDirection;
}

std::optional<std::size_t> Room::GetConnectedRoom(Direction direction) const
{
    return m_exits[DirectionIndex(direction)];
}

std::vector<Exit> Room::GetExits() const
{
    std::vector<Exit> exits;
    for (const Direction direction : DIRECTIONS)
    {
        const auto roomId = GetConnectedRoom(direction);
        if (roomId.has_value())
        {
            exits.push_back(Exit{ direction, *roomId });
        }
    }
    return exits;
}

std::vector<Direction> Room::GetFreeDirections() const
{
    std::vector<Direction> directions;
    for (const Direction direction : DIRECTIONS)
    {
        if (!GetConnectedRoom(direction).has_value())
        {
            directions.push_back(direction);
        }
    }
    return directions;
}

bool Room::MarkVisited()
{
    const bool isFirstVisit = !m_isVisited;
    m_isVisited = true;
    return isFirstVisit;
}

void Room::MarkInspected()
{
    m_isInspected = true;
}

void Room::Connect(Direction direction, std::size_t roomId)
{
    m_exits[DirectionIndex(direction)] = roomId;
}

void Room::SetBossDirection(Direction direction)
{
    m_bossDirection = direction;
}

void Room::SetMonster(std::unique_ptr<Monster> monster)
{
    m_monster = std::move(monster);
}

void Room::SetShop(bool isShop)
{
    m_isShop = isShop;
}

}
