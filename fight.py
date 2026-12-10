import chess
import chess.engine

v2 = chess.engine.SimpleEngine.popen_uci(["./source/mainV2"])
v1 = chess.engine.SimpleEngine.popen_uci(["./source/chess", "--uci"])

board = chess.Board()
v2_limit = chess.engine.Limit(depth=3)
v1_limit = chess.engine.Limit(depth=4)

try:
    ply = 1
    while not board.is_game_over(claim_draw=True):
        if board.turn == chess.WHITE:
            engine = v2
            name = "AriaV2 (W)"
            limit = v2_limit
        else:
            engine = v1
            name = "AriaV1 (B)"
            limit = v1_limit

        result = engine.play(board, limit)
        board.push(result.move)
        print(f"\nMove {ply} - {name}: {result.move}")
        print(board)
        ply += 1

    outcome = board.outcome(claim_draw=True)
    print(f"\nResult: {outcome.result()} ({outcome.termination.name})")
finally:
    outcome = board.outcome(claim_draw=True)
    if outcome.winner == chess.WHITE:
        winner = "AriaV2 (White) wins!"
    elif outcome.winner == chess.BLACK:
        winner = "AriaV1 (Black) wins!"
    else:
        winner = "Draw!"
    print(f"\n{winner} [{outcome.result()} - {outcome.termination.name}]")