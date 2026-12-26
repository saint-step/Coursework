#pragma once

#include "room.hpp"

#include <cstddef>
#include <memory>
#include <random>
#include <vector>

namespace dnd
{

template <typename Coordinate>
struct GridPosition
{
    Coordinate column;
    Coordinate row;

    friend constexpr GridPosition operator+(
        const GridPosition& left,
        const GridPosition& right)
    {
        return { left.column + right.column, left.row + right.row };
    }

    friend constexpr bool operator==(
        const GridPosition&,
        const GridPosition&) = default;
};

using RoomPosition = GridPosition<std::size_t>;

class Dungeon
{
private:
    std::vector<std::unique_ptr<Room>> m_rooms;
    std::size_t m_currentRoomId;
    std::size_t m_bossRoomId;
    std::size_t m_shopRoomId;
    std::mt19937 m_randomEngine;
    std::vector<RoomPosition> m_roomPositions;
    int m_monsterSpawnPercent;
    int m_enemyStatPercent;

    void GenerateConnections();
    Direction ConnectRooms(
        std::size_t firstRoomId,
        std::size_t secondRoomId,
        Direction direction);
    void PopulateFirstVisit(Room& room);

public:
    explicit Dungeon(int roomCount);
    Dungeon(int roomCount, std::mt19937::result_type seed);
    Dungeon(int roomCount, int monsterSpawnPercent, int enemyStatPercent);
    Dungeon(
        int roomCount,
        int monsterSpawnPercent,
        int enemyStatPercent,
        std::mt19937::result_type seed);

    [[nodiscard]] Room& GetCurrentRoom();
    [[nodiscard]] const Room& GetCurrentRoom() const;
    [[nodiscard]] const Room& GetRoom(std::size_t roomId) const;
    [[nodiscard]] RoomPosition GetRoomPosition(std::size_t roomId) const;
    [[nodiscard]] int GetRoomCount() const;
    [[nodiscard]] std::size_t GetBossRoomId() const;
    [[nodiscard]] std::size_t GetShopRoomId() const;
    [[nodiscard]] int GetMonsterSpawnPercent() const;
    [[nodiscard]] int GetEnemyStatPercent() const;
    bool Move(Direction direction);
};

}
