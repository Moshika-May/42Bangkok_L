from .baseclasses import Creature, TransformCapability


class Flameling(Creature):

    def __init__(self) -> None:
        super().__init__(self.__class__.__name__, "Fire")

    def attack(self) -> str:
        return f"{self._name} uses Ember!"


class Pyrodon(Creature):

    def __init__(self) -> None:
        super().__init__("Pyrodon", "Fire/Flying")

    def attack(self) -> str:
        return f"{self._name} uses Flamethrower!"


class Shiftling(Creature, TransformCapability):

    def __init__(self) -> None:
        Creature.__init__(self, "Shiftling", "Normal")

    def attack(self) -> str:
        return (
            f"{self._name} performs a boosted strike!"
            if self._transformed else
            f"{self._name} attacks normally."
        )

    def transform(self) -> None:
        print(
            f"{self._name} is already evolved!"
            if self._transformed else
            f"{self._name} shifts into a sharper form!"
        )
        self._transformed = True

    def revert(self) -> None:
        print(
            f"{self._name} returns to normal."
            if self._transformed else
            f"{self._name} is already in its base form!"
        )
        self._transformed = False


class Morphagon(Creature, TransformCapability):

    def __init__(self) -> None:
        Creature.__init__(self, "Morphagon", "Normal/Dragon")

    def attack(self) -> str:
        return (
            f"{self._name} unleashes a devastating morph strike!"
            if self._transformed else
            f"{self._name} attacks normally."
        )

    def transform(self) -> None:
        print(
            f"{self._name} is already evolved!"
            if self._transformed else
            f"{self._name} morphs into a dragonic battle form!"
        )
        self._transformed = True

    def revert(self) -> None:
        print(
            f"{self._name} stabilizes its form."
            if self._transformed else
            f"{self._name} is already in its base form!"
        )
        self._transformed = False
