#include "console_ui.hpp"

#include "game_constants.hpp"

#ifdef _WIN32
#include <windows.h>
#ifdef GetClassName
#undef GetClassName
#endif
#endif

#include <algorithm>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <utility>

namespace dnd
{

namespace
{

constexpr std::size_t MAX_EVENTS{ 4 };
constexpr std::size_t PANEL_HEIGHT{ 32 };
constexpr std::size_t ROOM_PICTURE_WIDTH{ 33 };
constexpr std::size_t ROOM_PICTURE_HEIGHT{ 7 };
constexpr std::size_t MAP_ROOM_WIDTH{ 5 };
constexpr std::size_t MAP_ROOM_HEIGHT{ 3 };
constexpr std::size_t MAP_COLUMN_STEP{ 6 };
constexpr std::size_t MAP_ROW_STEP{ 4 };
constexpr std::size_t MAP_GRID_WIDTH{ DUNGEON_GRID_COLUMNS };
constexpr std::size_t MAP_GRID_HEIGHT{ DUNGEON_GRID_ROWS };

std::pair<std::size_t, std::size_t> PanelWidths(int consoleWidth)
{
    const std::size_t terminalWidth = static_cast<std::size_t>(
        std::max(86, consoleWidth - 1));
    const std::size_t rightWidth = std::clamp(
        terminalWidth * 42 / 100,
        std::size_t{ 36 },
        std::size_t{ 52 });
    return { terminalWidth - rightWidth - 7, rightWidth };
}

std::size_t Utf8Length(std::string_view text)
{
    std::size_t length = 0;
    for (const unsigned char character : text)
    {
        if ((character & 0xC0U) != 0x80U)
        {
            ++length;
        }
    }
    return length;
}

std::size_t ByteOffsetForColumn(std::string_view text, std::size_t column)
{
    std::size_t byteOffset = 0;
    std::size_t displayColumn = 0;
    while (byteOffset < text.size() && displayColumn < column)
    {
        const unsigned char character = static_cast<unsigned char>(text[byteOffset]);
        const std::size_t byteLength = (character & 0x80U) == 0
            ? 1
            : ((character & 0xE0U) == 0xC0U
                ? 2
                : ((character & 0xF0U) == 0xE0U ? 3 : 4));
        if (byteOffset + byteLength > text.size())
        {
            break;
        }
        byteOffset += byteLength;
        ++displayColumn;
    }
    return byteOffset;
}

std::string FitToWidth(std::string_view text, std::size_t width)
{
    std::size_t characterCount = 0;
    std::size_t byteCount = 0;
    while (byteCount < text.size() && characterCount < width)
    {
        const unsigned char character = static_cast<unsigned char>(text[byteCount]);
        const std::size_t byteLength = (character & 0x80U) == 0
            ? 1
            : ((character & 0xE0U) == 0xC0U ? 2 : ((character & 0xF0U) == 0xE0U ? 3 : 4));
        if (byteCount + byteLength > text.size())
        {
            break;
        }
        byteCount += byteLength;
        ++characterCount;
    }

    std::string result{ text.substr(0, byteCount) };
    if (characterCount < width)
    {
        result.append(width - characterCount, ' ');
    }
    return result;
}

std::string BoxHeader(std::string_view label, std::size_t width)
{
    const std::size_t innerWidth = width - 2;
    const std::size_t labelWidth = Utf8Length(label) + 2;
    const std::size_t leftPadding = (innerWidth - labelWidth) / 2;
    return "+" + std::string(leftPadding, '-')
        + " " + std::string{ label } + " "
        + std::string(innerWidth - labelWidth - leftPadding, '-') + "+";
}

std::string BoxContent(std::string_view text, std::size_t width)
{
    return "|" + FitToWidth(text, width - 2) + "|";
}

std::string BoxFooter(std::size_t width)
{
    return "+" + std::string(width - 2, '-') + "+";
}

std::string CenteredText(std::string_view text, std::size_t width)
{
    const std::size_t textWidth = std::min(Utf8Length(text), width);
    const std::size_t leftPadding = (width - textWidth) / 2;
    std::string result(leftPadding, ' ');
    result += FitToWidth(text, textWidth);
    result.append(width - leftPadding - textWidth, ' ');
    return result;
}

std::string RoomNumber(std::size_t roomId)
{
    std::ostringstream stream;
    stream << std::setw(2) << std::setfill('0') << roomId + 1;
    return stream.str();
}

}

void ConsoleUI::Initialize()
{
#ifdef _WIN32
    const HANDLE output = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode{};
    if (output != INVALID_HANDLE_VALUE && GetConsoleMode(output, &mode) != 0)
    {
        m_ansiEnabled =
            SetConsoleMode(output, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING) != 0;

        CONSOLE_SCREEN_BUFFER_INFO bufferInfo{};
        if (GetConsoleScreenBufferInfo(output, &bufferInfo) != 0)
        {
            m_consoleWidth = bufferInfo.srWindow.Right - bufferInfo.srWindow.Left + 1;
        }
    }
#endif
}

void ConsoleUI::ClearEvents()
{
    m_events.clear();
}

void ConsoleUI::RenderResult(bool victory) const
{
    std::vector<Line> left{
        { "", EventCategory::eInfo, false },
        { "+============+", EventCategory::eInfo, true },
        { "|  " + std::string{ victory ? "ПОБЕДА" : "ПОРАЖЕНИЕ" } + "  |",
          victory ? EventCategory::eSuccess : EventCategory::eError,
          true },
        { "+============+", EventCategory::eInfo, true }
    };
    std::vector<Line> right{
        { victory ? "Подземелье пройдено." : "Герой погиб.",
          victory ? EventCategory::eSuccess : EventCategory::eError,
          true }
    };
    DrawPanels(
        "ИТОГ",
        left,
        "ИНФОРМАЦИЯ",
        right,
        "");
}

void ConsoleUI::Log(EventCategory category, std::string message)
{
    m_events.push_back(Event{ category, std::move(message) });
    if (m_events.size() > MAX_EVENTS)
    {
        m_events.pop_front();
    }
}

void ConsoleUI::RenderMainMenu(std::string_view prompt) const
{
    std::vector<Line> left{
        { "Текстовая пошаговая RPG", EventCategory::eInfo, true },
        { "", EventCategory::eInfo, false },
        { "Доступные классы:", EventCategory::eInfo, true },
        { "Воин — выносливый боец: 120 HP, 6-10 урона", EventCategory::eInfo, false },
        { "Маг — дальний бой: 100 HP, 8-12 урона, укл. +5%", EventCategory::eInfo, false },
        { "Разбойник — высокий урон: 60 HP, 10-14 урона, укл. +10%", EventCategory::eInfo, false },
        { "Паладин — защитник: 140 HP, 5-9 урона, входящий урон -2", EventCategory::eInfo, false },
        { "Следопыт — меткий стрелок: 75 HP, попадание обычной атаки +10%", EventCategory::eInfo, false },
        { "Берсерк — ярость: 85 HP, урон 11-15, при HP <50% урон +3", EventCategory::eInfo, false },
        { "Клирик — целитель: 110 HP, урон 7-11, зелья восстанавливают на 10 HP больше", EventCategory::eInfo, false },
        { "Некромант — 70 HP, 9-13 урона, монеты врагов +5%", EventCategory::eInfo, false },
        { "Ассасин — 65 HP, 12-16 урона, укл. +15%, сильная атака точнее на 10%", EventCategory::eInfo, false },
        { "Друид — 115 HP, 7-11 урона, монеты врагов +2%, укл. +5%", EventCategory::eInfo, false },
        { "", EventCategory::eInfo, false },
        { "1. Начать игру", EventCategory::eSuccess, true },
        { "2. Выход", EventCategory::eInfo, true }
    };

    std::vector<Line> right{
        { "Текстовая пошаговая RPG о", EventCategory::eInfo, false },
        { "прохождении подземелья.", EventCategory::eInfo, false },
        { "", EventCategory::eInfo, false },
        { "Исследуйте комнаты,", EventCategory::eInfo, false },
        { "сражайтесь с монстрами и", EventCategory::eInfo, false },
        { "победите финального босса.", EventCategory::eInfo, false }
    };

    if (!m_events.empty())
    {
        right.push_back({ "", EventCategory::eInfo, false });
        right.push_back({ "ПОСЛЕДНЕЕ СОБЫТИЕ", EventCategory::eInfo, true });
        right.push_back({
            EventLabel(m_events.back().category) + " " + m_events.back().message,
            m_events.back().category,
            true
        });
    }

    DrawPanels("ПОДЗЕМЕЛЬЕ", left, "ИНФОРМАЦИЯ", right, prompt);
}

void ConsoleUI::RenderGame(
    const Character& hero,
    const Dungeon& dungeon,
    const std::vector<std::string>& actions,
    std::string_view prompt,
    const Monster* battleMonster) const
{
    const Room& room = dungeon.GetCurrentRoom();
    std::vector<Line> left;
    left.push_back({
        "Комната " + RoomNumber(room.GetId()) + "/" + std::to_string(dungeon.GetRoomCount())
            + " | " + std::string{ hero.GetClassName() },
        EventCategory::eInfo,
        true
    });
    left.push_back({
        "Здоровье: " + std::to_string(hero.GetHealth()) + "/"
            + std::to_string(hero.GetMaxHealth()) + " HP | Урон: "
            + std::to_string(hero.GetAttackDamage() - DAMAGE_VARIANCE) + "-"
            + std::to_string(hero.GetAttackDamage() + DAMAGE_VARIANCE),
        EventCategory::eInfo,
        true
    });
    left.push_back({
        "Уровень " + std::to_string(hero.GetLevel()) + " | Опыт "
            + std::to_string(hero.GetExperience()) + "/"
            + std::to_string(hero.GetExperienceToNextLevel())
            + " | Очки навыков: " + std::to_string(hero.GetSkillPoints()),
        EventCategory::eInfo,
        true
    });
    left.push_back({
        "Монеты: " + std::to_string(hero.GetCoins()),
        EventCategory::eWarning,
        true
    });
    left.push_back({
        "Изворотливость: " + std::to_string(hero.GetEvasionChance()) + "%",
        EventCategory::eSuccess,
        true
    });
    if (hero.GetStoneSkinTurns() > 0)
    {
        left.push_back({
            "Каменная кожа: " + std::to_string(hero.GetStoneSkinTurns()) + " ход.",
            EventCategory::eInfo,
            true
        });
    }
    if (hero.GetStrengthTurns() > 0)
    {
        left.push_back({
            "Зелье силы: " + std::to_string(hero.GetStrengthTurns()) + " ход.",
            EventCategory::eWarning,
            true
        });
    }
    left.push_back({
        hero.IsSuperAttackReady()
            ? "Суперудар: ГОТОВ"
            : "Суперудар: заряд " + std::to_string(hero.GetSuperAttackKills()) + "/"
                + std::to_string(hero.GetSuperAttackKillsRequired()),
        hero.IsSuperAttackReady() ? EventCategory::eSuccess : EventCategory::eInfo,
        true
    });
    left.push_back({ "", EventCategory::eInfo, false });
    left.push_back({ "КОМНАТА", EventCategory::eRoom, true });

    for (const std::string& line : BuildRoomPicture(room))
    {
        left.push_back({ line, EventCategory::eRoom, false });
    }

    if (room.GetBossDirection().has_value())
    {
        left.push_back({
            "Внимание: " + std::string{ DirectionName(*room.GetBossDirection()) }
                + " ведёт к финальному боссу.",
            EventCategory::eWarning,
            true
        });
    }
    if (battleMonster != nullptr && battleMonster->IsAlive())
    {
        left.push_back({
            "БОЙ: " + std::string{ battleMonster->GetName() }
                + " | HP " + std::to_string(battleMonster->GetHealth())
                + " | урон "
                + std::to_string(std::max(
                    1,
                    battleMonster->GetAttackDamage() - DAMAGE_VARIANCE))
                + "-" + std::to_string(
                    battleMonster->GetAttackDamage() + DAMAGE_VARIANCE),
            EventCategory::eCombat,
            true
        });
    }

    const std::size_t leftWidth = PanelWidths(m_consoleWidth).first;
    left.push_back({ "", EventCategory::eInfo, false });
    left.push_back({ BoxHeader("ИНВЕНТАРЬ", leftWidth), EventCategory::eInfo, true });
    const auto addPotionInventoryLine =
        [&](std::string_view name, int count, std::string_view detail)
    {
        const std::string text =
            std::string{ name } + ": " + std::to_string(count) + " шт." + std::string{ detail };
        left.push_back({
            BoxContent(text, leftWidth),
            EventCategory::eHealing,
            false,
            1,
            Utf8Length(name)
        });
    };
    const auto hasAndAdd =
        [&](PotionType type,
            std::string_view name,
            std::string_view detail)
    {
        const int count = hero.GetPotionCount(type);
        if (count > 0)
        {
            addPotionInventoryLine(name, count, detail);
        }
    };
    hasAndAdd(
        PotionType::eSmallHealth,
        "Малое зелье здоровья",
        " (30 HP)");
    hasAndAdd(
        PotionType::eMediumHealth,
        "Среднее зелье здоровья",
        " (55 HP)");
    hasAndAdd(
        PotionType::eLargeHealth,
        "Большое зелье здоровья",
        " (85 HP)");
    hasAndAdd(
        PotionType::eStoneSkin,
        "Зелье каменной кожи",
        " (урон -4, 3 хода)");
    hasAndAdd(
        PotionType::eStrength,
        "Зелье силы",
        " (+5 урона, 3 хода)");
    left.push_back({ BoxFooter(leftWidth), EventCategory::eInfo, true });

    left.push_back({ "", EventCategory::eInfo, false });
    left.push_back({ "ДЕЙСТВИЯ", EventCategory::eInfo, true });
    for (const std::string& action : actions)
    {
        left.push_back({ action, EventCategory::eInfo, false });
    }

    left.push_back({ "", EventCategory::eInfo, false });
    left.push_back({ "ПОСЛЕДНИЕ СОБЫТИЯ", EventCategory::eInfo, true });
    if (m_events.empty())
    {
        left.push_back({ "Пока ничего не произошло.", EventCategory::eInfo, false });
    }
    else
    {
        for (auto event = m_events.rbegin(); event != m_events.rend(); ++event)
        {
            left.push_back({
                EventLabel(event->category) + " " + event->message,
                event->category,
                true
            });
        }
    }

    const bool isInBattle = battleMonster != nullptr && battleMonster->IsAlive();
    DrawPanels(
        "ИГРА",
        left,
        "КАРТА ПОДЗЕМЕЛЬЯ",
        BuildMap(dungeon, isInBattle),
        prompt);
}

void ConsoleUI::ClearScreen() const
{
    if (m_ansiEnabled)
    {
        std::cout << "\x1b[2J\x1b[H";
    }
}

void ConsoleUI::DrawPanels(
    std::string_view leftTitle,
    const std::vector<Line>& left,
    std::string_view rightTitle,
    const std::vector<Line>& right,
    std::string_view prompt) const
{
    ClearScreen();

    const auto [leftWidth, rightWidth] = PanelWidths(m_consoleWidth);
    const std::string border = "+"
        + std::string(leftWidth + 2, '-')
        + "+"
        + std::string(rightWidth + 2, '-')
        + "+";

    const auto writeCell = [&](std::string_view text,
                               EventCategory category,
                               bool colored,
                               std::size_t colorStart,
                               std::size_t colorLength,
                               const std::vector<Line::ColoredRange>& colorRanges,
                               std::size_t width)
    {
        const std::string fitted = FitToWidth(text, width);
        if (m_ansiEnabled && !colorRanges.empty())
        {
            std::size_t displayPosition = 0;
            std::cout << EventColor(EventCategory::eInfo);
            std::vector<Line::ColoredRange> sortedRanges = colorRanges;
            std::sort(
                sortedRanges.begin(),
                sortedRanges.end(),
                [](const Line::ColoredRange& first,
                   const Line::ColoredRange& second)
                {
                    if (first.start != second.start)
                    {
                        return first.start < second.start;
                    }
                    return first.length > second.length;
                });
            for (const Line::ColoredRange& range : sortedRanges)
            {
                if (range.start >= width)
                {
                    continue;
                }
                if (range.start < displayPosition)
                {
                    continue;
                }
                const std::size_t visibleLength =
                    std::min(range.length, width - range.start);
                const std::size_t startByte =
                    ByteOffsetForColumn(fitted, range.start);
                const std::size_t endByte =
                    ByteOffsetForColumn(fitted, range.start + visibleLength);
                if (range.start > displayPosition)
                {
                    const std::size_t displayByte =
                        ByteOffsetForColumn(fitted, displayPosition);
                    std::cout << fitted.substr(displayByte, startByte - displayByte);
                }
                std::cout << EventColor(range.category)
                          << fitted.substr(startByte, endByte - startByte)
                          << EventColor(EventCategory::eInfo);
                displayPosition = range.start + visibleLength;
            }
            const std::size_t displayByte =
                ByteOffsetForColumn(fitted, displayPosition);
            std::cout << fitted.substr(displayByte) << "\x1b[0m";
        }
        else if (m_ansiEnabled && colorLength > 0 && colorStart < width)
        {
            const std::size_t visibleColorLength = std::min(colorLength, width - colorStart);
            const std::size_t colorStartByte = ByteOffsetForColumn(fitted, colorStart);
            const std::size_t colorEndByte =
                ByteOffsetForColumn(fitted, colorStart + visibleColorLength);
            std::cout << EventColor(EventCategory::eInfo)
                      << fitted.substr(0, colorStartByte)
                      << EventColor(category)
                      << fitted.substr(colorStartByte, colorEndByte - colorStartByte)
                      << EventColor(EventCategory::eInfo)
                      << fitted.substr(colorEndByte)
                      << "\x1b[0m";
        }
        else
        {
            if (m_ansiEnabled && colored)
            {
                std::cout << EventColor(category);
            }
            std::cout << fitted;
            if (m_ansiEnabled && colored)
            {
                std::cout << "\x1b[0m";
            }
        }
    };

    const auto writeRow = [&](const Line& first, const Line& second)
    {
        std::cout << "| ";
        writeCell(
            first.text,
            first.category,
            first.colored,
            first.colorStart,
            first.colorLength,
            first.colorRanges,
            leftWidth);
        std::cout << " | ";
        writeCell(
            second.text,
            second.category,
            second.colored,
            second.colorStart,
            second.colorLength,
            second.colorRanges,
            rightWidth);
        std::cout << " |\n";
    };

    std::cout << border << "\n";
    writeRow(
        Line{ std::string{ leftTitle }, EventCategory::eInfo, true },
        Line{ std::string{ rightTitle }, EventCategory::eInfo, true });
    std::cout << border << "\n";

    for (std::size_t index = 0; index < PANEL_HEIGHT; ++index)
    {
        writeRow(
            index < left.size() ? left[index] : Line{},
            index < right.size() ? right[index] : Line{});
    }

    std::cout << border << "\n";
    if (!prompt.empty())
    {
        std::cout << prompt;
    }
    std::cout.flush();
}

std::vector<ConsoleUI::Line> ConsoleUI::BuildMap(
    const Dungeon& dungeon,
    bool isInBattle) const
{
    struct Cell
    {
        std::optional<std::size_t> roomId;
        std::optional<std::size_t> layoutRoomId;
        bool unknown{ false };
    };
    struct Edge
    {
        std::size_t firstRoomId;
        std::size_t secondRoomId;
        Direction direction;
    };
    struct RoomOpenings
    {
        bool north{ false };
        bool east{ false };
        bool south{ false };
        bool west{ false };
    };

    const std::size_t mapWidth = PanelWidths(m_consoleWidth).second;
    const std::size_t columnStep = std::max(
        MAP_ROOM_WIDTH,
        std::min(
            MAP_COLUMN_STEP,
            (mapWidth - MAP_ROOM_WIDTH) / (MAP_GRID_WIDTH - 1)));
    const std::size_t mapGridWidth =
        (MAP_GRID_WIDTH - 1) * columnStep + MAP_ROOM_WIDTH;
    const std::size_t mapGridHeight =
        (MAP_GRID_HEIGHT - 1) * MAP_ROW_STEP + MAP_ROOM_HEIGHT;
    const std::size_t leftOffset = (mapWidth - mapGridWidth) / 2;
    const std::size_t topOffset = (PANEL_HEIGHT - mapGridHeight) / 2;
    const std::size_t currentRoomId = dungeon.GetCurrentRoom().GetId();
    std::vector<Cell> cells(MAP_GRID_WIDTH * MAP_GRID_HEIGHT);
    std::vector<RoomOpenings> openings(static_cast<std::size_t>(dungeon.GetRoomCount()));
    std::vector<Edge> edges;

    const auto cellIndex = [](RoomPosition position)
    {
        return position.row * MAP_GRID_WIDTH + position.column;
    };
    const auto roomTopLeft = [&](std::size_t roomId)
    {
        const RoomPosition position = dungeon.GetRoomPosition(roomId);
        return std::pair{
            leftOffset + position.column * columnStep,
            topOffset + position.row * MAP_ROW_STEP
        };
    };
    const auto setOpening = [](RoomOpenings& roomOpenings, Direction direction)
    {
        switch (direction)
        {
        case Direction::eNorth:
            roomOpenings.north = true;
            break;
        case Direction::eEast:
            roomOpenings.east = true;
            break;
        case Direction::eSouth:
            roomOpenings.south = true;
            break;
        case Direction::eWest:
            roomOpenings.west = true;
            break;
        }
    };

    for (std::size_t roomId = 0;
         roomId < static_cast<std::size_t>(dungeon.GetRoomCount());
         ++roomId)
    {
        const RoomPosition position = dungeon.GetRoomPosition(roomId);
        Cell& cell = cells[cellIndex(position)];
        cell.layoutRoomId = roomId;
        const Room& room = dungeon.GetRoom(roomId);
        if (!room.IsVisited())
        {
            continue;
        }

        cell.roomId = roomId;
        if (!room.IsInspected())
        {
            continue;
        }

        for (const Exit& exit : room.GetExits())
        {
            const Room& neighbor = dungeon.GetRoom(exit.roomId);
            Cell& neighborCell = cells[cellIndex(dungeon.GetRoomPosition(exit.roomId))];
            setOpening(openings[roomId], exit.direction);
            setOpening(openings[exit.roomId], Opposite(exit.direction));
            if (neighbor.IsVisited())
            {
                const bool edgeExists = std::any_of(
                    edges.begin(),
                    edges.end(),
                    [&](const Edge& edge)
                    {
                        return (edge.firstRoomId == roomId
                                && edge.secondRoomId == exit.roomId)
                            || (edge.firstRoomId == exit.roomId
                                && edge.secondRoomId == roomId);
                    });
                if (!edgeExists)
                {
                    edges.push_back({ roomId, exit.roomId, exit.direction });
                }
            }
            else
            {
                neighborCell.unknown = true;
                edges.push_back({ roomId, exit.roomId, exit.direction });
            }
        }
    }

    std::vector<std::string> canvas(PANEL_HEIGHT, std::string(mapWidth, ' '));
    std::vector<std::vector<Line::ColoredRange>> roomColorRanges(PANEL_HEIGHT);
    const std::size_t shopRoomId = dungeon.GetShopRoomId();
    for (const Edge& edge : edges)
    {
        const auto [firstLeft, firstTop] = roomTopLeft(edge.firstRoomId);
        const auto [secondLeft, secondTop] = roomTopLeft(edge.secondRoomId);
        switch (edge.direction)
        {
        case Direction::eNorth:
        {
            const std::size_t centerX = firstLeft + MAP_ROOM_WIDTH / 2;
            for (std::size_t y = secondTop + MAP_ROOM_HEIGHT; y < firstTop; ++y)
            {
                canvas[y][centerX] = '|';
            }
            break;
        }
        case Direction::eEast:
        {
            const std::size_t centerY = firstTop + MAP_ROOM_HEIGHT / 2;
            for (std::size_t x = firstLeft + MAP_ROOM_WIDTH; x < secondLeft; ++x)
            {
                canvas[centerY][x] = '-';
            }
            break;
        }
        case Direction::eSouth:
        {
            const std::size_t centerX = firstLeft + MAP_ROOM_WIDTH / 2;
            for (std::size_t y = firstTop + MAP_ROOM_HEIGHT; y < secondTop; ++y)
            {
                canvas[y][centerX] = '|';
            }
            break;
        }
        case Direction::eWest:
        {
            const std::size_t centerY = firstTop + MAP_ROOM_HEIGHT / 2;
            for (std::size_t x = secondLeft + MAP_ROOM_WIDTH; x < firstLeft; ++x)
            {
                canvas[centerY][x] = '-';
            }
            break;
        }
        }
    }

    for (std::size_t index = 0; index < cells.size(); ++index)
    {
        Cell& cell = cells[index];
        if (!cell.roomId.has_value() && !cell.unknown)
        {
            continue;
        }

        const auto [left, top] = roomTopLeft(*cell.layoutRoomId);
        canvas[top].replace(left, MAP_ROOM_WIDTH, "+---+");
        canvas[top + 1][left] = '|';
        canvas[top + 1][left + MAP_ROOM_WIDTH - 1] = '|';
        canvas[top + 2].replace(left, MAP_ROOM_WIDTH, "+---+");

        const RoomOpenings& roomOpenings = openings[*cell.layoutRoomId];
        if (roomOpenings.north)
        {
            canvas[top][left + MAP_ROOM_WIDTH / 2] = ' ';
        }
        if (roomOpenings.east)
        {
            canvas[top + 1][left + MAP_ROOM_WIDTH - 1] = ' ';
        }
        if (roomOpenings.south)
        {
            canvas[top + 2][left + MAP_ROOM_WIDTH / 2] = ' ';
        }
        if (roomOpenings.west)
        {
            canvas[top + 1][left] = ' ';
        }

        const std::string label = cell.roomId.has_value()
            ? CenteredText(RoomNumber(*cell.roomId), MAP_ROOM_WIDTH - 2)
            : " ? ";
        canvas[top + 1].replace(left + 1, MAP_ROOM_WIDTH - 2, label);
        if (cell.roomId.has_value())
        {
            EventCategory roomCategory;
            if (cell.roomId == currentRoomId)
            {
                roomCategory = isInBattle
                    ? EventCategory::eCombat
                    : EventCategory::eSuccess;
            }
            else if (cell.roomId == shopRoomId)
            {
                roomCategory = EventCategory::eWarning;
            }
            else
            {
                switch (*cell.roomId % 4)
                {
                case 0:
                    roomCategory = EventCategory::eRoom;
                    break;
                case 1:
                    roomCategory = EventCategory::eHealing;
                    break;
                case 2:
                    roomCategory = EventCategory::eWarning;
                    break;
                default:
                    roomCategory = EventCategory::eInfo;
                    break;
                }
            }

            roomColorRanges[top].push_back({
                left,
                MAP_ROOM_WIDTH,
                roomCategory
            });
            roomColorRanges[top + 1].push_back({
                left,
                std::size_t{ 1 },
                roomCategory
            });
            roomColorRanges[top + 1].push_back({
                left + 1,
                std::size_t{ 2 },
                cell.roomId == currentRoomId
                    ? (isInBattle
                        ? EventCategory::eCombat
                        : EventCategory::eSuccess)
                    : (cell.roomId == shopRoomId
                        ? EventCategory::eWarning
                        : EventCategory::eInfo)
            });
            roomColorRanges[top + 1].push_back({
                left + MAP_ROOM_WIDTH - 1,
                std::size_t{ 1 },
                roomCategory
            });
            roomColorRanges[top + 2].push_back({
                left,
                MAP_ROOM_WIDTH,
                roomCategory
            });
        }
    }

    std::vector<Line> lines;
    lines.reserve(PANEL_HEIGHT);
    for (std::size_t rowIndex = 0; rowIndex < canvas.size(); ++rowIndex)
    {
        std::string& row = canvas[rowIndex];
        while (!row.empty() && row.back() == ' ')
        {
            row.pop_back();
        }
        Line line;
        line.text = std::move(row);
        line.category = EventCategory::eInfo;
        line.colorRanges = std::move(roomColorRanges[rowIndex]);
        lines.push_back(std::move(line));
    }
    return lines;
}

std::vector<std::string> ConsoleUI::BuildRoomPicture(const Room& room) const
{
    const std::size_t insideWidth = ROOM_PICTURE_WIDTH - 2;
    std::vector<std::string> picture(ROOM_PICTURE_HEIGHT, std::string(ROOM_PICTURE_WIDTH, ' '));

    picture.front() = "+" + std::string(insideWidth, '-') + "+";
    picture.back() = "+" + std::string(insideWidth, '-') + "+";
    picture[1].front() = '|';
    picture[1].back() = '|';
    picture[2].front() = '|';
    picture[2].back() = '|';
    picture[3].front() = '|';
    picture[3].back() = '|';
    picture[4].front() = '|';
    picture[4].back() = '|';
    picture[5].front() = '|';
    picture[5].back() = '|';

    if (room.IsInspected())
    {
        const std::size_t center = ROOM_PICTURE_WIDTH / 2;
        for (const Exit& exit : room.GetExits())
        {
            switch (exit.direction)
            {
            case Direction::eNorth:
                picture.front()[center] = '^';
                break;
            case Direction::eEast:
                picture[3].back() = '>';
                break;
            case Direction::eSouth:
                picture.back()[center] = 'v';
                break;
            case Direction::eWest:
                picture[3].front() = '<';
                break;
            }
        }
    }

    std::string roomLabel;
    if (room.IsBossRoom())
    {
        roomLabel = "ФИНАЛЬНАЯ КОМНАТА";
    }
    else if (room.IsShop())
    {
        roomLabel = "МАГАЗИН " + RoomNumber(room.GetId());
    }
    else if (room.HasLiveMonster()
             && room.GetMonster()->GetName() == "Страж глубин")
    {
        roomLabel = "МИНИ-БОСС " + RoomNumber(room.GetId());
    }
    else
    {
        roomLabel = "КОМНАТА " + RoomNumber(room.GetId());
    }
    picture[2].replace(1, insideWidth, CenteredText(roomLabel, insideWidth));

    std::string detail;
    if (!room.IsInspected())
    {
        detail = "НЕ ОСМОТРЕНА";
    }
    else if (room.HasLiveMonster())
    {
        const Monster* monster = room.GetMonster();
        detail = "ВРАГ: " + std::string{ monster->GetName() };
    }
    else if (room.IsBossRoom())
    {
        detail = "БОСС ПОБЕЖДЁН";
    }
    else
    {
        detail = "ВРАГОВ НЕТ";
    }
    picture[3].replace(1, insideWidth, CenteredText(detail, insideWidth));
    if (room.IsInspected())
    {
        for (const Exit& exit : room.GetExits())
        {
            if (exit.direction == Direction::eEast)
            {
                picture[3].back() = '>';
            }
            else if (exit.direction == Direction::eWest)
            {
                picture[3].front() = '<';
            }
        }
    }

    return picture;
}

std::string ConsoleUI::EventLabel(EventCategory category) const
{
    switch (category)
    {
    case EventCategory::eRoom:
        return "[КОМНАТА]";
    case EventCategory::eCombat:
        return "[БОЙ]";
    case EventCategory::eHealing:
        return "[ЛЕЧЕНИЕ]";
    case EventCategory::eWarning:
        return "[ВНИМАНИЕ]";
    case EventCategory::eSuccess:
        return "[УСПЕХ]";
    case EventCategory::eError:
        return "[ОШИБКА]";
    case EventCategory::eInfo:
        return "[СИСТЕМА]";
    }
    return "[СИСТЕМА]";
}

std::string ConsoleUI::EventColor(EventCategory category) const
{
    switch (category)
    {
    case EventCategory::eRoom:
        return "\x1b[36m";
    case EventCategory::eCombat:
        return "\x1b[31m";
    case EventCategory::eHealing:
        return "\x1b[32m";
    case EventCategory::eWarning:
        return "\x1b[33m";
    case EventCategory::eSuccess:
        return "\x1b[92m";
    case EventCategory::eError:
        return "\x1b[91m";
    case EventCategory::eInfo:
        return "\x1b[37m";
    }
    return "\x1b[0m";
}

}
