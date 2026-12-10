import heapq

GOAL = (1, 2, 3, 4, 5, 6, 7, 8, 0)
GOAL_POS = {v: (i // 3, i % 3) for i, v in enumerate(GOAL) if v != 0}
MOVES = (("Up", -1, 0), ("Down", 1, 0), ("Left", 0, -1), ("Right", 0, 1))


def solvable(state):
    tiles = [x for x in state if x != 0]
    inv = sum(
        tiles[i] > tiles[j]
        for i in range(len(tiles))
        for j in range(i + 1, len(tiles))
    )
    return inv % 2 == 0


def dist(state):
    total = 0
    for i, v in enumerate(state):
        if v != 0:
            r, c = divmod(i, 3)
            gr, gc = GOAL_POS[v]
            total += abs(r - gr) + abs(c - gc)
    return total


def neighbors(state):
    z = state.index(0)
    zr, zc = divmod(z, 3)
    res = []
    for name, dr, dc in MOVES:
        nr, nc = zr + dr, zc + dc
        if 0 <= nr < 3 and 0 <= nc < 3:
            nxt = list(state)
            swap = nr * 3 + nc
            nxt[z], nxt[swap] = nxt[swap], nxt[z]
            res.append((name, tuple(nxt)))
    return res


def solve(start):
    if not solvable(start):
        return None
    heap = [(dist(start), 0, start)]
    parent = {start: (None, "Start")}
    cost = {start: 0}

    while heap:
        _, g, cur = heapq.heappop(heap)
        if g > cost[cur]:
            continue
        if cur == GOAL:
            path = []
            while cur is not None:
                prev, move = parent[cur]
                path.append((move, cur))
                cur = prev
            return path[::-1]
        for move, nxt in neighbors(cur):
            ng = g + 1
            if ng < cost.get(nxt, float("inf")):
                cost[nxt] = ng
                parent[nxt] = (cur, move)
                heapq.heappush(heap, (ng + dist(nxt), ng, nxt))
    return None


def show(state):
    for r in range(3):
        print(" ".join("_" if v == 0 else str(v) for v in state[r * 3 : r * 3 + 3]))


def main():
    raw = input("Enter 9 digits (0 for blank, default 1 2 3 4 0 6 7 5 8): ").strip()
    start = tuple(int(x) for x in raw.split()) if raw else (1, 2, 3, 4, 0, 6, 7, 5, 8)
    path = solve(start)
    if not path:
        print("Unsolvable.")
        return
    print(f"Solved in {len(path) - 1} moves:\n")
    for step, (move, state) in enumerate(path):
        print("Start" if step == 0 else f"Step {step}: {move}")
        show(state)
        print()


if __name__ == "__main__":
    main()
