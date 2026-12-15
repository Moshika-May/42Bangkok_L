import random
import typing


def gen_event(names: list[str], actions: list[str]) -> typing.Generator[
        tuple[str, str], None, None]:
    while True:
        name = random.choice(names)
        action = random.choice(actions)
        yield (name, action)


def consume_event(events: list[tuple[str, str]]) -> typing.Generator[
        tuple[str, str], None, None]:
    while events:
        index = random.randrange(len(events))
        event = events.pop(index)
        yield event


def main() -> None:
    print("=== Game Data Stream Processor ===")
    names = ["alice", "bob", "dave", "david", "selene"]
    actions = [
            "run", "eat", "sleep", "grab", "move", "climb", "swim",
            "release", "use"
    ]
    stream = gen_event(names, actions)
    for i in range(1000):
        name, action = next(stream)
        print(f"Event {i}: Player {name} did action {action}")

    events: list[tuple[str, str]] = []
    for i in range(10):
        events.append(next(stream))
    print(f"Built list of {len(events)} events: {events}")

    for event in consume_event(events):
        print(f"Got event from list: {event}")
        print(f"Remains in list: {events}")


if __name__ == "__main__":
    main()
