#pragma once

#include "monster.hpp"

#include <array>
#include <cstddef>
#include <memory>
#include <optional>
#include <string_view>
#include <vector>

namespace dnd
{

enum class Direction
{
    eNorth,
    eEast,
    eSouth,
    eWest
};

struct Exit
{
    Direction direction;
    std::size_t roomId;
};

[[nodiscard]] Direction Opposite(Direction direction);
[[nodiscard]] std::string_view DirectionName(Direction direction);

class Room
{
private:
    std::size_t m_id;
    bool m_isBossRoom;
    bool m_isVisited{ false };
    bool m_isInspected{ false };
    bool m_isShop{ false };
    std::array<std::optional<std::size_t>, 4> m_exits{};
    std::optional<Direction> m_bossDirection;
    std::unique_ptr<Monster> m_monster;

public:
    Room(std::size_t id, bool isBossRoom);

    [[nodiscard]] std::size_t GetId() const;
    [[nodiscard]] bool IsBossRoom() const;
    [[nodiscard]] bool IsVisited() const;
    [[nodiscard]] bool IsInspected() const;
    [[nodiscard]] bool HasLiveMonster() const;
    [[nodiscard]] bool IsShop() const;
    [[nodiscard]] Monster* GetMonster();
    [[nodiscard]] const Monster* GetMonster() const;
    [[nodiscard]] std::optional<Direction> GetBossDirection() const;
    [[nodiscard]] std::optional<std::size_t> GetConnectedRoom(Direction direction) const;
    [[nodiscard]] std::vector<Exit> GetExits() const;
    [[nodiscard]] std::vector<Direction> GetFreeDirections() const;

    bool MarkVisited();
    void MarkInspected();
    void Connect(Direction direction, std::size_t roomId);
    void SetBossDirection(Direction direction);
    void SetMonster(std::unique_ptr<Monster> monster);
    void SetShop(bool isShop);
};

}
