import java.util.ArrayDeque;
import java.util.Arrays;
import java.util.Deque;
import java.util.List;

final class ConsoleUI
{
    private static final int MAP_ROOM_WIDTH = 5;
    private static final int MAP_ROOM_HEIGHT = 3;
    private static final int MAP_COLUMN_STEP = 6;
    private static final int MAP_ROW_STEP = 4;
    private static final int MAX_EVENTS = 4;
    private final Deque<String> events = new ArrayDeque<>();
    private final boolean colorsEnabled = System.console() != null;

    void log(String message)
    {
        events.addLast(message);
        while (events.size() > MAX_EVENTS)
        {
            events.removeFirst();
        }
    }

    void clearEvents()
    {
        events.clear();
    }

    void renderMenu()
    {
        System.out.println("\n============================================================");
        System.out.println("                 ТЕКСТОВОЕ ПОДЗЕМЕЛЬЕ");
        System.out.println("============================================================");
        System.out.println("Пошаговая RPG: исследуйте комнаты, сражайтесь и победите босса.");
        System.out.println("1. Начать игру");
        System.out.println("2. Выход");
    }

    void renderGame(Hero hero, Dungeon dungeon, List<String> actions,
            String prompt, Monster battleMonster)
    {
        Room room = dungeon.currentRoom();
        System.out.println("\n------------------------------------------------------------");
        System.out.println(hero.status());
        System.out.println("Комната " + (room.id() + 1) + "/" + dungeon.roomCount()
                + (room.shop() ? " | Магазин" : "")
                + (room.bossRoom() ? " | БОСС" : ""));
        for (String line : roomPicture(room, battleMonster))
        {
            System.out.println(line);
        }
        if (battleMonster != null)
        {
            System.out.println(battleMonster.name() + " | HP: " + battleMonster.health());
        }
        System.out.println("Карта подземелья:");
        List<String> map = buildMap(dungeon);
        for (int row = 0; row < map.size(); row++)
        {
            System.out.println(colorMapLine(map.get(row), row, dungeon, battleMonster != null));
        }
        System.out.println("На карте: * — текущая комната, S — магазин.");
        if (dungeon.room(dungeon.shopRoomId()).visited() && !room.shop())
        {
            System.out.println("Магазин отмечен на карте: комната "
                    + (dungeon.shopRoomId() + 1) + ".");
        }
        System.out.println("События:");
        if (events.isEmpty())
        {
            System.out.println("  Пока ничего не произошло.");
        }
        else
        {
            for (String event : events)
            {
                System.out.println("  " + event);
            }
        }
        for (String action : actions)
        {
            System.out.println(action);
        }
        System.out.print(prompt);
    }

    void renderResult(boolean victory)
    {
        System.out.println("\n+======================================+");
        System.out.println(victory ? "|                ПОБЕДА               |"
                : "|              ПОРАЖЕНИЕ              |");
        System.out.println("+======================================+");
    }

    private List<String> roomPicture(Room room, Monster monster)
    {
        String title = room.bossRoom() ? "БОСС"
                : monster != null && monster.alive() ? "БОЙ"
                : room.shop() ? "МАГАЗИН" : "КОМНАТА";
        String north = room.inspected() && room.exits().stream()
                .anyMatch(exit -> exit.direction() == Direction.NORTH) ? "^" : " ";
        String east = room.inspected() && room.exits().stream()
                .anyMatch(exit -> exit.direction() == Direction.EAST) ? ">" : " ";
        String south = room.inspected() && room.exits().stream()
                .anyMatch(exit -> exit.direction() == Direction.SOUTH) ? "v" : " ";
        String west = room.inspected() && room.exits().stream()
                .anyMatch(exit -> exit.direction() == Direction.WEST) ? "<" : " ";
        return List.of(
                "       " + north,
                "  +-----------+",
                "  | " + String.format("%-9s", title) + " |",
                "  " + west + "|           |" + east,
                "  +-----" + south + "-----+");
    }

    private List<String> buildMap(Dungeon dungeon)
    {
        int width = (GameRules.GRID_WIDTH - 1) * MAP_COLUMN_STEP + MAP_ROOM_WIDTH;
        int height = (GameRules.GRID_HEIGHT - 1) * MAP_ROW_STEP + MAP_ROOM_HEIGHT;
        char[][] canvas = new char[height][width];
        for (char[] row : canvas)
        {
            Arrays.fill(row, ' ');
        }

        boolean[] visible = new boolean[dungeon.roomCount()];
        boolean[] unknown = new boolean[dungeon.roomCount()];
        for (int id = 0; id < dungeon.roomCount(); id++)
        {
            Room room = dungeon.room(id);
            visible[id] = room.visited();
            if (room.visited() && room.inspected())
            {
                for (Exit exit : room.exits())
                {
                    if (!dungeon.room(exit.roomId()).visited())
                    {
                        unknown[exit.roomId()] = true;
                    }
                }
            }
        }

        for (int id = 0; id < dungeon.roomCount(); id++)
        {
            if (!visible[id] && !unknown[id])
            {
                continue;
            }
            Position position = dungeon.position(id);
            int x = position.column() * MAP_COLUMN_STEP;
            int y = position.row() * MAP_ROW_STEP;
            drawRoom(canvas, x, y, visible[id], id,
                    id == dungeon.currentRoom().id(), dungeon.room(id).shop());
        }

        for (int id = 0; id < dungeon.roomCount(); id++)
        {
            Room room = dungeon.room(id);
            if (room.visited() && room.inspected())
            {
                for (Exit exit : room.exits())
                {
                    drawConnector(canvas, dungeon.position(id), exit.direction());
                }
            }
        }

        return Arrays.stream(canvas).map(String::new).toList();
    }

    private void drawRoom(char[][] canvas, int x, int y, boolean visited,
            int roomId, boolean current, boolean shop)
    {
        String top = "+---+";
        for (int i = 0; i < MAP_ROOM_WIDTH; i++)
        {
            canvas[y][x + i] = top.charAt(i);
            canvas[y + 2][x + i] = top.charAt(i);
        }
        if (visited && shop)
        {
            canvas[y][x + 1] = 'S';
        }
        canvas[y + 1][x] = '|';
        canvas[y + 1][x + MAP_ROOM_WIDTH - 1] = '|';
        String label = visited ? String.format("%02d", roomId + 1) : "??";
        canvas[y + 1][x + 1] = visited ? label.charAt(0) : ' ';
        canvas[y + 1][x + 2] = visited ? label.charAt(1) : '?';
        canvas[y + 1][x + 3] = current ? '*' : ' ';
    }

    private void drawConnector(char[][] canvas, Position source,
            Direction direction)
    {
        int x = source.column() * MAP_COLUMN_STEP;
        int y = source.row() * MAP_ROW_STEP;
        switch (direction)
        {
            case NORTH -> canvas[y - 1][x + MAP_ROOM_WIDTH / 2] = '|';
            case EAST -> canvas[y + 1][x + MAP_ROOM_WIDTH] = '-';
            case SOUTH -> canvas[y + MAP_ROOM_HEIGHT][x + MAP_ROOM_WIDTH / 2] = '|';
            case WEST -> canvas[y + 1][x - 1] = '-';
        }
        switch (direction)
        {
            case NORTH -> canvas[y][x + MAP_ROOM_WIDTH / 2] = ' ';
            case EAST -> canvas[y + 1][x + MAP_ROOM_WIDTH - 1] = ' ';
            case SOUTH -> canvas[y + MAP_ROOM_HEIGHT - 1][x + MAP_ROOM_WIDTH / 2] = ' ';
            case WEST -> canvas[y + 1][x] = ' ';
        }
    }

    private String colorMapLine(String line, int row, Dungeon dungeon, boolean inBattle)
    {
        if (!colorsEnabled)
        {
            return line;
        }
        StringBuilder colored = new StringBuilder(line.length() + 40);
        String activeColor = "";
        for (int column = 0; column < line.length(); column++)
        {
            String color = roomBorderColor(row, column, dungeon, inBattle);
            if (!color.equals(activeColor))
            {
                if (!activeColor.isEmpty())
                {
                    colored.append("\u001B[0m");
                }
                if (!color.isEmpty())
                {
                    colored.append(color);
                }
                activeColor = color;
            }
            colored.append(line.charAt(column));
        }
        if (!activeColor.isEmpty())
        {
            colored.append("\u001B[0m");
        }
        return colored.toString();
    }

    private String roomBorderColor(int row, int column,
            Dungeon dungeon, boolean inBattle)
    {
        for (int id = 0; id < dungeon.roomCount(); id++)
        {
            Room room = dungeon.room(id);
            if (!room.visited())
            {
                continue;
            }
            Position position = dungeon.position(id);
            int left = position.column() * MAP_COLUMN_STEP;
            int top = position.row() * MAP_ROW_STEP;
            boolean horizontalBorder = (row == top || row == top + MAP_ROOM_HEIGHT - 1)
                    && column >= left && column < left + MAP_ROOM_WIDTH;
            boolean verticalBorder = row == top + 1
                    && (column == left || column == left + MAP_ROOM_WIDTH - 1);
            if (!horizontalBorder && !verticalBorder)
            {
                continue;
            }
            if (room.id() == dungeon.currentRoom().id())
            {
                return inBattle ? "\u001B[31m" : "\u001B[32m";
            }
            if (room.shop())
            {
                return "\u001B[33m";
            }
            return switch (id % 4)
            {
                case 0 -> "\u001B[36m";
                case 1 -> "\u001B[34m";
                case 2 -> "\u001B[35m";
                default -> "\u001B[37m";
            };
        }
        return "";
    }
}
