WIN_LINES = (
    (0, 1, 2), (3, 4, 5), (6, 7, 8),
    (0, 3, 6), (1, 4, 7), (2, 5, 8),
    (0, 4, 8), (2, 4, 6),
)


def show(board):
    c = [board[i] if board[i] != " " else str(i + 1) for i in range(9)]
    print(f"\n {c[0]} | {c[1]} | {c[2]} ")
    print("---+---+---")
    print(f" {c[3]} | {c[4]} | {c[5]} ")
    print("---+---+---")
    print(f" {c[6]} | {c[7]} | {c[8]} \n")


def winner(board):
    for a, b, c in WIN_LINES:
        if board[a] != " " and board[a] == board[b] == board[c]:
            return board[a]
    return "Draw" if " " not in board else None


def pick(board, player):
    while True:
        move = input(f"Player {player} (1-9): ").strip()
        if move.isdigit() and 1 <= int(move) <= 9:
            i = int(move) - 1
            if board[i] == " ":
                return i
        print("Invalid move, try again.")


def play():
    board = [" "] * 9
    player = "X"
    while True:
        show(board)
        board[pick(board, player)] = player
        res = winner(board)
        if res:
            show(board)
            print("It's a draw!" if res == "Draw" else f"Player {res} wins!")
            break
        player = "O" if player == "X" else "X"


if __name__ == "__main__":
    play()
