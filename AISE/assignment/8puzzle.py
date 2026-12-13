import heapq

goal = (1, 2, 3, 4, 5, 6, 7, 8, 0)
goal_pos = {num: (i // 3, i % 3) for i, num in enumerate(goal) if num != 0}
moves = (("Up", -1, 0), ("Down", 1, 0), ("Left", 0, -1), ("Right", 0, 1))


def solvable(board):
    tiles = [x for x in board if x != 0]
    count = 0
    for i in range(len(tiles)):
        for j in range(i + 1, len(tiles)):
            if tiles[i] > tiles[j]:
                count += 1
    return count % 2 == 0


def dist(board):
    total = 0
    for i, num in enumerate(board):
        if num != 0:
            row, col = divmod(i, 3)
            target_row, target_col = goal_pos[num]
            total += abs(row - target_row) + abs(col - target_col)
    return total


def neighbors(board):
    blank = board.index(0)
    row, col = divmod(blank, 3)
    result = []
    for name, dr, dc in moves:
        new_row, new_col = row + dr, col + dc
        if 0 <= new_row < 3 and 0 <= new_col < 3:
            new_board = list(board)
            swap = new_row * 3 + new_col
            new_board[blank], new_board[swap] = new_board[swap], new_board[blank]
            result.append((name, tuple(new_board)))
    return result


def solve(start):
    if not solvable(start):
        return None
    pq = [(dist(start), 0, start)]
    parent = {start: (None, "Start")}
    cost = {start: 0}

    while pq:
        _, steps, board = heapq.heappop(pq)
        if steps > cost[board]:
            continue
        if board == goal:
            path = []
            while board is not None:
                prev, move = parent[board]
                path.append((move, board))
                board = prev
            return path[::-1]
        for move, next_board in neighbors(board):
            new_steps = steps + 1
            if new_steps < cost.get(next_board, float("inf")):
                cost[next_board] = new_steps
                parent[next_board] = (board, move)
                heapq.heappush(pq, (new_steps + dist(next_board), new_steps, next_board))
    return None


def show(board):
    for r in range(3):
        print(" ".join("_" if x == 0 else str(x) for x in board[r * 3 : r * 3 + 3]))


def main():
    raw = input("Enter 9 digits (0 for blank, default 1 2 3 4 0 6 7 5 8): ").strip()
    start = tuple(int(x) for x in raw.split()) if raw else (1, 2, 3, 4, 0, 6, 7, 5, 8)
    path = solve(start)
    if not path:
        print("Unsolvable.")
        return
    print(f"Solved in {len(path) - 1} moves:\n")
    for step, (move, board) in enumerate(path):
        print("Start" if step == 0 else f"Step {step}: {move}")
        show(board)
        print()


if __name__ == "__main__":
    main()
