import sys


def math(scores: list) -> None:
    avg = sum(scores) / len(scores)
    print(f"Scores processed: {scores}")
    print(f"Total players: {len(scores)}")
    print(f"Total score: {sum(scores)}")
    print(f"Average score: {avg:.1f}")
    print(f"High score: {max(scores)}")
    print(f"Low score: {min(scores)}")
    print(f"Score range: {max(scores) - min(scores)}")


def ft_score_analytics() -> None:
    argc = len(sys.argv)
    scores = []
    print("=== Player Score Analytics ===")
    for arg in sys.argv[1:]:
        try:
            score = int(arg)
            scores.append(score)
        except ValueError:
            print(f"Invalid parameter: '{arg}'")

    if argc < 2 or len(scores) == 0:
        print(
            "No scores provided. Usage: python3 ft_score_analytics.py"
            " <score1> <score2> ..."
        )
        return

    math(scores)


if __name__ == "__main__":
    ft_score_analytics()
