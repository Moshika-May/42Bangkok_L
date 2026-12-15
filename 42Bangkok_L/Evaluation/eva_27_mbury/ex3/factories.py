from abc import ABC, abstractmethod
from .baseclasses import Creature
from .creatures import Flameling, Pyrodon, Shiftling, Morphagon


class CreatureFactory(ABC):

    @abstractmethod
    def create_base(self) -> Creature:
        raise NotImplementedError

    @abstractmethod
    def create_evolved(self) -> Creature:
        raise NotImplementedError


class FlameFactory(CreatureFactory):

    def create_base(self) -> Flameling:
        return Flameling()

    def create_evolved(self) -> Pyrodon:
        return Pyrodon()


class TransformCreatureFactory(CreatureFactory):

    def create_base(self) -> Shiftling:
        return Shiftling()

    def create_evolved(self) -> Morphagon:
        return Morphagon()
