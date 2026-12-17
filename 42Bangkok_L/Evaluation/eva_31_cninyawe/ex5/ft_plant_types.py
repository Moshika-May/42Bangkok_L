class Plant:
    """Common features of every plant: name, height and age.

    The height and the age are protected: they are only changed through
    methods that check the new value first.
    """

    def __init__(self, name: str, height: float, age: int,
                 growth_rate: float = 1.0) -> None:
        """Create a plant. An invalid value is replaced by 0."""
        self.name = name
        self.growth_rate = growth_rate
        self._height = 0.0
        self._age = 0
        if self._is_valid_height(height):
            self._height = height
        if self._is_valid_age(age):
            self._age = age

    def _is_valid_height(self, height: float) -> bool:
        """Tell if a height can be stored, with an error if not."""
        if height < 0:
            print(f"{self.name}: Error, height can't be negative")
            return False
        return True

    def _is_valid_age(self, age: int) -> bool:
        """Tell if an age can be stored, with an error if not."""
        if age < 0:
            print(f"{self.name}: Error, age can't be negative")
            return False
        return True

    def get_height(self) -> float:
        """Return the height in centimeters."""
        return self._height

    def get_age(self) -> int:
        """Return the age in days."""
        return self._age

    def set_height(self, height: float) -> None:
        """Change the height, unless the new one is negative."""
        if self._is_valid_height(height):
            self._height = height
            print(f"Height updated: {height}cm")
        else:
            print("Height update rejected")

    def set_age(self, age: int) -> None:
        """Change the age, unless the new one is negative."""
        if self._is_valid_age(age):
            self._age = age
            print(f"Age updated: {age} days")
        else:
            print("Age update rejected")

    def show(self) -> None:
        """Display the plant on one line."""
        print(f"{self.name}: {self._height:.1f}cm, {self._age} days old")

    def grow(self) -> None:
        """Add one day of growth to the height."""
        self._height = round(self._height + self.growth_rate, 1)

    def age(self) -> None:
        """Make the plant one day older."""
        self._age += 1


class Flower(Plant):
    """A plant with a color, which can bloom."""

    def __init__(self, name: str, height: float, age: int, color: str,
                 growth_rate: float = 1.0) -> None:
        """Create a flower that has not bloomed yet."""
        super().__init__(name, height, age, growth_rate)
        self.color = color
        self._blooming = False

    def bloom(self) -> None:
        """Make the flower bloom."""
        self._blooming = True

    def show(self) -> None:
        """Display the plant, then its color and whether it blooms."""
        super().show()
        print(f" Color: {self.color}")
        if self._blooming:
            print(f" {self.name} is blooming beautifully!")
        else:
            print(f" {self.name} has not bloomed yet")


class Tree(Plant):
    """A plant with a trunk, which can produce shade."""

    def __init__(self, name: str, height: float, age: int,
                 trunk_diameter: float, growth_rate: float = 1.0) -> None:
        """Create a tree with the diameter of its trunk in centimeters."""
        super().__init__(name, height, age, growth_rate)
        self.trunk_diameter = trunk_diameter

    def produce_shade(self) -> None:
        """Display the size of the shade: the height by the trunk width."""
        print(f"Tree {self.name} now produces a shade of "
              f"{self.get_height():.1f}cm long and "
              f"{self.trunk_diameter:.1f}cm wide.")

    def show(self) -> None:
        """Display the plant, then the diameter of its trunk."""
        super().show()
        print(f" Trunk diameter: {self.trunk_diameter:.1f}cm")


class Vegetable(Plant):
    """A plant that gets more nutritious as it grows and ages.

    grow() and age() each add 0.5, so a full day adds 1.
    """

    def __init__(self, name: str, height: float, age: int,
                 harvest_season: str, growth_rate: float = 1.0) -> None:
        """Create a vegetable with no nutritional value yet."""
        super().__init__(name, height, age, growth_rate)
        self.harvest_season = harvest_season
        self.nutritional_value = 0.0

    def grow(self) -> None:
        """Grow like any plant, and become more nutritious."""
        super().grow()
        self.nutritional_value += 0.5

    def age(self) -> None:
        """Age like any plant, and become more nutritious."""
        super().age()
        self.nutritional_value += 0.5

    def show(self) -> None:
        """Display the plant, then its season and nutritional value."""
        super().show()
        print(f" Harvest season: {self.harvest_season}")
        print(f" Nutritional value: {round(self.nutritional_value)}")


if __name__ == "__main__":
    print("=== Garden Plant Types ===")
    print("=== Flower")
    rose = Flower("Rose", 15.0, 10, "red")
    rose.show()
    print("[asking the rose to bloom]")
    rose.bloom()
    rose.show()

    print("=== Tree")
    oak = Tree("Oak", 200.0, 365, 5.0)
    oak.show()
    print("[asking the oak to produce shade]")
    oak.produce_shade()

    print("=== Vegetable")
    tomato = Vegetable("Tomato", 5.0, 10, "April", 2.1)
    tomato.show()
    print("[make tomato grow and age for 20 days]")
    for _ in range(20):
        tomato.grow()
        tomato.age()
    tomato.show()
