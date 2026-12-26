#pragma once

#include "character.hpp"
#include "dungeon.hpp"

#include <deque>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace dnd
{

enum class EventCategory
{
    eInfo,
    eRoom,
    eCombat,
    eHealing,
    eWarning,
    eSuccess,
    eError
};

class ConsoleUI
{
private:
    struct Event
    {
        EventCategory category;
        std::string message;
    };

    struct Line
    {
        struct ColoredRange
        {
            std::size_t start;
            std::size_t length;
            EventCategory category;
        };
        std::string text;
        EventCategory category{ EventCategory::eInfo };
        bool colored{ false };
        std::size_t colorStart{ 0 };
        std::size_t colorLength{ 0 };
        std::vector<ColoredRange> colorRanges;
        Line() = default;
        Line(
            std::string lineText,
            EventCategory lineCategory,
            bool isColored,
            std::size_t start = 0,
            std::size_t length = 0)
            : text{ std::move(lineText) }
            , category{ lineCategory }
            , colored{ isColored }
            , colorStart{ start }
            , colorLength{ length }
        {
        }
    };

    std::deque<Event> m_events;
    bool m_ansiEnabled{ false };
    int m_consoleWidth{ 110 };

    void ClearScreen() const;
    void DrawPanels(
        std::string_view leftTitle,
        const std::vector<Line>& left,
        std::string_view rightTitle,
        const std::vector<Line>& right,
        std::string_view prompt) const;
    [[nodiscard]] std::vector<Line> BuildMap(const Dungeon& dungeon, bool isInBattle) const;
    [[nodiscard]] std::vector<std::string> BuildRoomPicture(const Room& room) const;
    [[nodiscard]] std::string EventLabel(EventCategory category) const;
    [[nodiscard]] std::string EventColor(EventCategory category) const;

public:
    void Initialize();
    void ClearEvents();
    void Log(EventCategory category, std::string message);
    void RenderMainMenu(std::string_view prompt) const;
    void RenderResult(bool victory) const;
    void RenderGame(
        const Character& hero,
        const Dungeon& dungeon,
        const std::vector<std::string>& actions,
        std::string_view prompt,
        const Monster* battleMonster = nullptr) const;
};

}
