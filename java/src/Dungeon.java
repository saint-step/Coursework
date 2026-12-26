import java.util.ArrayList;
import java.util.EnumMap;
import java.util.List;
import java.util.Map;
import java.util.concurrent.ThreadLocalRandom;

enum Direction
{
    NORTH,
    EAST,
    SOUTH,
    WEST;

    Direction opposite()
    {
        return values()[(ordinal() + 2) % values().length];
    }
}

record Position(int column, int row)
{
    Position plus(Position other)
    {
        return new Position(column + other.column, row + other.row);
    }
}

record Exit(Direction direction, int roomId)
{
}

final class Room
{
    private final int id;
    private final boolean bossRoom;
    private final Map<Direction, Integer> exits =
            new EnumMap<>(Direction.class);
    private boolean visited;
    private boolean inspected;
    private boolean shop;
    private Direction bossDirection;
    private Monster monster;

    Room(int id, boolean bossRoom)
    {
        this.id = id;
        this.bossRoom = bossRoom;
    }

    int id() { return id; }
    boolean bossRoom() { return bossRoom; }
    boolean visited() { return visited; }
    boolean inspected() { return inspected; }
    boolean shop() { return shop; }
    Direction bossDirection() { return bossDirection; }
    Monster monster() { return monster; }
    boolean hasLiveMonster() { return monster != null && monster.alive(); }
    void setShop() { shop = true; }
    void setBossDirection(Direction direction) { bossDirection = direction; }
    void setMonster(Monster value) { monster = value; }
    boolean markVisited() { boolean first = !visited; visited = true; return first; }
    void markInspected() { inspected = true; }

    void connect(Direction direction, int otherRoom)
    {
        exits.put(direction, otherRoom);
    }

    List<Exit> exits()
    {
        List<Exit> result = new ArrayList<>();
        for (Direction direction : Direction.values())
        {
            Integer target = exits.get(direction);
            if (target != null)
            {
                result.add(new Exit(direction, target));
            }
        }
        return result;
    }
}

final class Dungeon
{
    private record Candidate(int parent, Direction direction, Position position) { }
    private final List<Room> rooms = new ArrayList<>();
    private final List<Position> positions = new ArrayList<>();
    private final int bossRoomId;
    private final int shopRoomId;
    private final int monsterChance;
    private final int enemyPercent;
    private int currentRoomId;

    Dungeon(Difficulty difficulty)
    {
        bossRoomId = difficulty.roomCount() - 1;
        monsterChance = difficulty.monsterChance();
        enemyPercent = difficulty.enemyPercent();
        for (int id = 0; id < difficulty.roomCount(); id++)
        {
            rooms.add(new Room(id, id == bossRoomId));
            positions.add(null);
        }
        generateConnections();
        shopRoomId = ThreadLocalRandom.current().nextInt(bossRoomId);
        rooms.get(shopRoomId).setShop();
        if (enemyPercent >= 110 && bossRoomId > 2)
        {
            int miniRoom = ThreadLocalRandom.current().nextInt(1, bossRoomId);
            if (miniRoom == shopRoomId)
            {
                miniRoom = miniRoom == bossRoomId - 1 ? 1 : miniRoom + 1;
            }
            rooms.get(miniRoom).setMonster(new MiniBoss(enemyPercent));
        }
        rooms.get(bossRoomId).setMonster(new DungeonBoss(enemyPercent));
        rooms.get(0).markVisited();
    }

    int roomCount() { return rooms.size(); }
    int bossRoomId() { return bossRoomId; }
    int shopRoomId() { return shopRoomId; }
    Room currentRoom() { return rooms.get(currentRoomId); }
    Room room(int id) { return rooms.get(id); }
    Position position(int id) { return positions.get(id); }

    boolean move(Direction direction)
    {
        Room current = currentRoom();
        if (!current.inspected() || current.hasLiveMonster())
        {
            return false;
        }
        Integer target = current.exits().stream()
                .filter(exit -> exit.direction() == direction)
                .map(Exit::roomId)
                .findFirst().orElse(null);
        if (target == null)
        {
            return false;
        }
        currentRoomId = target;
        Room next = currentRoom();
        if (next.markVisited())
        {
            populate(next);
        }
        return true;
    }

    private void generateConnections()
    {
        boolean[][] occupied = new boolean[GameRules.GRID_HEIGHT][GameRules.GRID_WIDTH];
        positions.set(0, new Position(GameRules.GRID_WIDTH / 2, GameRules.GRID_HEIGHT / 2));
        occupied[positions.get(0).row()][positions.get(0).column()] = true;
        Map<Direction, Position> offsets = Map.of(
                Direction.NORTH, new Position(0, -1),
                Direction.EAST, new Position(1, 0),
                Direction.SOUTH, new Position(0, 1),
                Direction.WEST, new Position(-1, 0));
        for (int id = 1; id < rooms.size(); id++)
        {
            List<Candidate> candidates = new ArrayList<>();
            for (int parent = 0; parent < id; parent++)
            {
                Position parentPosition = positions.get(parent);
                for (Direction direction : Direction.values())
                {
                    if (rooms.get(parent).exits().stream()
                            .anyMatch(exit -> exit.direction() == direction))
                    {
                        continue;
                    }
                    Position next = parentPosition.plus(offsets.get(direction));
                    if (next.column() >= 0 && next.column() < GameRules.GRID_WIDTH
                            && next.row() >= 0 && next.row() < GameRules.GRID_HEIGHT
                            && !occupied[next.row()][next.column()])
                    {
                        candidates.add(new Candidate(parent, direction, next));
                    }
                }
            }
            if (candidates.isEmpty())
            {
                throw new IllegalStateException("Не удалось создать карту подземелья");
            }
            Candidate chosen = candidates.get(
                    ThreadLocalRandom.current().nextInt(candidates.size()));
            rooms.get(chosen.parent()).connect(chosen.direction(), id);
            rooms.get(id).connect(chosen.direction().opposite(), chosen.parent());
            positions.set(id, chosen.position());
            occupied[chosen.position().row()][chosen.position().column()] = true;
            if (id == bossRoomId)
            {
                rooms.get(chosen.parent()).setBossDirection(chosen.direction());
            }
        }
    }

    private void populate(Room room)
    {
        if (room.bossRoom() || room.id() == 0)
        {
            return;
        }
        if (ThreadLocalRandom.current().nextInt(1, 101) <= monsterChance)
        {
            room.setMonster(Monster.random(enemyPercent));
        }
    }
}
