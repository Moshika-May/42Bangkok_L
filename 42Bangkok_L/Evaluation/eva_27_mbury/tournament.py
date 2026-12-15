from ex3 import CreatureFactory, FlameFactory, TransformCreatureFactory
from ex4 import (
    AggressiveStrategy,
    BattleStrategy,
    InvalidStrategyError,
    NormalStrategy,
)


def battle(opponents: list[tuple[CreatureFactory, BattleStrategy]]) -> None:
    fighters = [
        (factory.create_base(), strategy) for factory, strategy in opponents
    ]
    print("*** Tournament ***")
    print(f"{len(fighters)} opponents involved")
    try:
        for i, (creature_a, strategy_a) in enumerate(fighters):
            for creature_b, strategy_b in fighters[i + 1:]:
                print()
                print("* Battle *")
                print(creature_a.describe())
                print(" vs.")
                print(creature_b.describe())
                print(" now fight!")
                strategy_a.act(creature_a)
                strategy_b.act(creature_b)
    except InvalidStrategyError as e:
        print(f"Battle error, aborting tournament: {e}")


def describe_opponents(
    opponents: list[tuple[CreatureFactory, BattleStrategy]]
) -> str:
    labels = [
        f"({factory.create_base().name}+{strategy.name})"
        for factory, strategy in opponents
    ]
    return f" [ {', '.join(labels)} ]"


def main() -> None:
    flame = FlameFactory()
    transform = TransformCreatureFactory()
    normal = NormalStrategy()
    aggressive = AggressiveStrategy()

    tournaments: list[
        tuple[str, list[tuple[CreatureFactory, BattleStrategy]]]
    ] = [
        ("basic", [(flame, normal), (transform, aggressive)]),
        ("error", [(transform, aggressive), (flame, aggressive)]),
    ]
    for index, (label, opponents) in enumerate(tournaments):
        if index:
            print()
        print(f"Tournament {index} ({label})")
        print(describe_opponents(opponents))
        battle(opponents)


if __name__ == "__main__":
    main()
