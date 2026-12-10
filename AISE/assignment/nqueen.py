def solve(n):
    solutions = []
    cols = set()
    d1 = set()
    d2 = set()
    board = [-1] * n

    def place(row):
        if row == n:
            solutions.append(board.copy())
            return
        for col in range(n):
            if col in cols or (row - col) in d1 or (row + col) in d2:
                continue
            board[row] = col
            cols.add(col)
            d1.add(row - col)
            d2.add(row + col)
            place(row + 1)
            cols.remove(col)
            d1.remove(row - col)
            d2.remove(row + col)

    place(0)
    return solutions


def show(board):
    n = len(board)
    for col in board:
        print(" ".join("Q" if c == col else "." for c in range(n)))


def main():
    n = int(input("Enter N: ") or 8)
    solutions = solve(n)
    print(f"Total solutions: {len(solutions)}")
    if solutions:
        print("\nFirst solution:")
        show(solutions[0])


if __name__ == "__main__":
    main()
