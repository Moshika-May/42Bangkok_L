import abc
import typing


class DataProcessor(abc.ABC):

    def __init__(self) -> None:
        self._data: list[tuple[int, str]] = []
        self._count: int = 0

    @abc.abstractmethod
    def validate(self, data: typing.Any) -> bool:
        ...

    @abc.abstractmethod
    def ingest(self, data: typing.Any) -> None:
        ...

    def output(self) -> tuple[int, str]:
        return self._data.pop(0)


class NumericProcessor(DataProcessor):

    def validate(self, data: typing.Any) -> bool:
        return (
            isinstance(data, (int, float))
            and not isinstance(data, bool)
        ) or (
            isinstance(data, list)
            and all(
                isinstance(i, (int, float))
                and not isinstance(i, bool)
                for i in typing.cast(list[object], data)
            )
        )

    def ingest(self, data: float | list[int] | list[float]) -> None:

        if not self.validate(data):
            desc: list[str] | str = (
                type(data).__name__ if not isinstance(data, list) else
                sorted({type(i).__name__ for i in data})
            )
            raise TypeError(
                "Expected an integer, float, or list of either or both;" +
                f" got {desc}"
            )

        items = data if isinstance(data, list) else [data]
        for item in items:
            self._data.append((self._count, str(item)))
            self._count += 1


class TextProcessor(DataProcessor):

    def validate(self, data: typing.Any) -> bool:
        return isinstance(data, str) or (
            isinstance(data, list)
            and all(
                isinstance(i, str)
                for i in typing.cast(list[object], data)
            )
        )

    def ingest(self, data: str | list[str]) -> None:

        if not self.validate(data):
            desc: list[str] | str = (
                type(data).__name__ if not isinstance(data, list)
                else sorted({type(i).__name__ for i in data})
            )
            raise TypeError(
                "Expected a string, or list of strings;" +
                f"got {desc}"
            )

        items = data if isinstance(data, list) else [data]
        for item in items:
            self._data.append((self._count, item))
            self._count += 1


class LogProcessor(DataProcessor):

    @staticmethod
    def _is_log_entry(item: object) -> bool:
        return isinstance(item, dict) and all(
            isinstance(k, str) and isinstance(v, str)
            for k, v in item.items()
        )

    def validate(self, data: typing.Any) -> bool:
        return self._is_log_entry(data) or (
            isinstance(data, list)
            and all(
                self._is_log_entry(i)
                for i in typing.cast(list[object], data)
            )
        )

    def ingest(self, data: dict[str, str] | list[dict[str, str]]) -> None:

        if not self.validate(data):
            desc: list[str] | str = (
                type(data).__name__ if not isinstance(data, list)
                else sorted({type(i).__name__ for i in data})
            )
            raise TypeError(
                "Expected a dict of strings, or list of such dicts;" +
                f"got {desc}"
            )

        items = data if isinstance(data, list) else [data]
        for item in items:
            self._data.append((self._count, ": ".join(item.values())))
            self._count += 1


def main() -> None:
    print("=== Code Nexus - Data Processor ===")

    print("\nTesting Numeric Processor...")
    num = NumericProcessor()
    print(f" Trying to validate input '42': {num.validate(42)}")
    print(f" Trying to validate input 'Hello': {num.validate('Hello')}")
    print(
        " Test invalid ingestion of string 'foo'",
        "without prior validation:"
    )
    try:
        num.ingest("foo")  # type: ignore
    except TypeError as e:
        print(f" Got exception: {e}")
    nums: list[int] = [1, 2, 3, 4, 5]
    print(f" Processing data: {nums}")
    num.ingest(nums)
    print(" Extracting 3 values...")
    for _ in range(3):
        rank, val = num.output()
        print(f" Numeric value {rank}: {val}")

    print("\nTesting Text Processor...")
    txt = TextProcessor()
    print(f" Trying to validate input '42': {txt.validate(42)}")
    texts: list[str] = ["Hello", "Nexus", "World"]
    print(f" Processing data: {texts}")
    txt.ingest(texts)
    print(" Extracting 1 value...")
    for _ in range(1):
        rank, val = txt.output()
        print(f" Text value {rank}: {val}")

    print("\nTesting Log Processor...")
    log = LogProcessor()
    print(f" Trying to validate input 'Hello': {log.validate({'Hello': 'testing'})}")
    logs: list[dict[str, str]] = [
        {"log_level": "NOTICE", "log_message": "Connection to server"},
        {"log_level": "ERROR", "log_message": "Unauthorized access!!"},
    ]
    print(f" Processing data: {logs}")
    log.ingest(logs)
    print(" Extracting 2 values...")
    for _ in range(2):
        rank, val = log.output()
        print(f" Log entry {rank}: {val}")


if __name__ == "__main__":
    main()
