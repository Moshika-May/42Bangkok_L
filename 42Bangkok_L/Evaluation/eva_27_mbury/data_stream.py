import abc
import typing


class DataProcessor(abc.ABC):

    def __init__(self, name: str) -> None:
        self._name: str = name
        self._data: list[tuple[int, str]] = []
        self._count: int = 0

    @property
    def name(self) -> str:
        return self._name

    @property
    def count(self) -> int:
        return self._count

    @property
    def remaining(self) -> int:
        return len(self._data)

    @abc.abstractmethod
    def validate(self, data: typing.Any) -> bool:
        ...

    @abc.abstractmethod
    def ingest(self, data: typing.Any) -> None:
        ...

    def output(self) -> tuple[int, str]:
        return self._data.pop(0)


class NumericProcessor(DataProcessor):

    def __init__(self) -> None:
        super().__init__("Numeric Processor")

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

    def __init__(self) -> None:
        super().__init__("Text Processor")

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

    def __init__(self) -> None:
        super().__init__("Log Processor")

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


class DataStream:

    def __init__(self) -> None:
        self._procs: list[DataProcessor] = []

    def register_processor(self, proc: DataProcessor) -> None:
        self._procs.append(proc)

    def process_stream(self, stream: list[typing.Any]) -> None:

        for i in stream:
            for proc in self._procs:
                if proc.validate(i):
                    proc.ingest(i)
                    break
            else:
                print(
                    f"DataStream error - Can't process element in stream: {i}"
                )

    def print_processors_stats(self) -> None:

        if not self._procs:
            print("No processor found, no data")
        for proc in self._procs:
            print(
                f"{proc.name}: total {proc.count} items processed, remaining",
                f"{proc.remaining} on processor"
            )


def main() -> None:
    print("=== Code Nexus - Data Stream ===")

    print("\nInitialize Data Stream...")
    stream = DataStream()
    print("== DataStream statistics ==")
    stream.print_processors_stats()

    print("\nRegistering Numeric Processor")
    num = NumericProcessor()
    stream.register_processor(num)

    batch: list[typing.Any] = [
        "Hello world",
        [3.14, -1, 2.71],
        [
            {
                "log_level": "WARNING",
                "log_message": "Telnet access! Use ssh instead",
            },
            {
                "log_level": "INFO",
                "log_message": "User wil is connected",
            },
        ],
        42,
        ["Hi", "five"],
    ]
    print(f"\nSend first batch of data on stream: {batch}")
    stream.process_stream(batch)
    print("== DataStream statistics ==")
    stream.print_processors_stats()

    print("\nRegistering other data processors")
    txt = TextProcessor()
    log = LogProcessor()
    stream.register_processor(txt)
    stream.register_processor(log)
    print("Send the same batch again")
    stream.process_stream(batch)
    print("== DataStream statistics ==")
    stream.print_processors_stats()

    print(
        "\nConsume some elements from the data processors:",
        "Numeric 3, Text 2, Log 1"
    )
    for _ in range(3):
        _ = num.output()
    for _ in range(2):
        _ = txt.output()
    for _ in range(1):
        _ = log.output()
    print("== DataStream statistics ==")
    stream.print_processors_stats()


if __name__ == "__main__":
    main()
