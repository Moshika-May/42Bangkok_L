import random


TOTAL = [
        'Crafting Genius', 'Strategist', 'World Savior', 'Speed Runner',
        'Survivor', 'Master Explorer', 'Treasure Hunter', 'Unstoppable',
        'First Steps', 'Collector Supreme', 'Untouchable', 'Sharp Mind',
        'Boss Slayer'
]


def gen_player_achievements() -> set:
    num = random.randint(1, len(TOTAL))
    return set(random.sample(TOTAL, num))


def main() -> None:
    print("=== Achievement Tracker System ===")
    print()
    players = [
            ['Alice', gen_player_achievements()],
            ['Bob', gen_player_achievements()],
            ['Charlie', gen_player_achievements()],
            ['Dylan', gen_player_achievements()]
    ]
    for player, achi in players:
        print(f"Player {player}: {achi}")

    print(f"\nAll distinct achievements: {set(TOTAL)}")

    common = set(players[0][1])
    for player, achi in players[1:]:
        common = common.intersection(set(achi))
    print(f"\nCommon achievements: {common}\n")

    for player, achi in players:
        others: set = set()

        for o_player, o_achi in players:
            if player != o_player:
                others = others.union(set(o_achi))

            only = set(achi).difference(others)
        print(f"Only {player} has: {only}")

    print()
    total: set = set()
    for player, achi in players:
        total = total.union(set(achi))

    for player, achi in players:
        missing = total.difference(set(achi))
        print(f"{player} is missing: {missing}")


if __name__ == "__main__":
    main()
