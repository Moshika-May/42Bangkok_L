from abc import ABC, abstractmethod


class Creature(ABC):

    def __init__(self, name: str, creature_type: str) -> None:
        self._name: str = name
        self._type: str = creature_type

    @property
    def name(self) -> str:
        return self._name

    @abstractmethod
    def attack(self) -> str:
        ...

    def describe(self) -> str:
        return f"{self._name} is a {self._type} type Creature"


class TransformCapability(ABC):

    _transformed: bool = False

    @abstractmethod
    def transform(self) -> None:
        ...

    @abstractmethod
    def revert(self) -> None:
        ...
