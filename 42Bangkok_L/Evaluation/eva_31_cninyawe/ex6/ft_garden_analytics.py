class Plant:
    """Common features of every plant: name, height and age.

    The height and the age are protected: they are only changed through
    methods that check the new value first. Each plant also counts how
    its methods are used, in a Stats object.
    """

    class Stats:
        """Counts the calls to grow(), age() and show() of one plant."""

        def __init__(self) -> None:
            """Start every count at 0."""
            self._grow_calls = 0
            self._age_calls = 0
            self._show_calls = 0

        def record_grow(self) -> None:
            """Count one call to grow()."""
            self._grow_calls += 1

        def record_age(self) -> None:
            """Count one call to age()."""
            self._age_calls += 1

        def record_show(self) -> None:
            """Count one call to show()."""
            self._show_calls += 1

        def display(self) -> None:
            """Display the counts."""
            print(f"Stats: {self._grow_calls} grow, {self._age_calls} age, "
                  f"{self._show_calls} show")

    def __init__(self, name: str, height: float, age: int,
                 growth_rate: float = 1.0) -> None:
        """Create a plant. An invalid value is replaced by 0."""
        self.name = name
        self.growth_rate = growth_rate
        self._height = 0.0
        self._age = 0
        self._stats = Plant.Stats()
        if self._is_valid_height(height):
            self._height = height
        if self._is_valid_age(age):
            self._age = age

    @staticmethod
    def is_older_than_year(age: int) -> bool:
        """Tell if an age in days is more than a year."""
        return age > 365

    @classmethod
    def anonymous(cls) -> "Plant":
        """Create a plant before knowing anything about it."""
        return cls("Unknown plant", 0.0, 0)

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

    def get_stats(self) -> "Plant.Stats":
        """Return the statistics of the plant."""
        return self._stats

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
        self._stats.record_show()
        print(f"{self.name}: {self._height:.1f}cm, {self._age} days old")

    def grow(self) -> None:
        """Add one growth step to the height."""
        self._stats.record_grow()
        self._height = round(self._height + self.growth_rate, 1)

    def age(self, days: int = 1) -> None:
        """Make the plant older by a number of days."""
        self._stats.record_age()
        self._age += days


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


class Seed(Flower):
    """A flower that holds seeds once it has bloomed."""

    def __init__(self, name: str, height: float, age: int, color: str,
                 seeds: int, growth_rate: float = 1.0) -> None:
        """Create a flower that will hold a number of seeds after blooming."""
        super().__init__(name, height, age, color, growth_rate)
        self._seeds_when_bloomed = seeds
        self._seeds = 0

    def bloom(self) -> None:
        """Bloom like any flower, and get the seeds."""
        super().bloom()
        self._seeds = self._seeds_when_bloomed

    def show(self) -> None:
        """Display the flower, then its number of seeds."""
        super().show()
        print(f" Seeds: {self._seeds}")


class Tree(Plant):
    """A plant with a trunk, which can produce shade."""

    class Stats(Plant.Stats):
        """The statistics of a plant, plus the calls to produce_shade()."""

        def __init__(self) -> None:
            """Start every count at 0."""
            super().__init__()
            self._shade_calls = 0

        def record_shade(self) -> None:
            """Count one call to produce_shade()."""
            self._shade_calls += 1

        def display(self) -> None:
            """Display the counts of a plant, then the shade count."""
            super().display()
            print(f" {self._shade_calls} shade")

    def __init__(self, name: str, height: float, age: int,
                 trunk_diameter: float, growth_rate: float = 1.0) -> None:
        """Create a tree with the diameter of its trunk in centimeters."""
        super().__init__(name, height, age, growth_rate)
        self.trunk_diameter = trunk_diameter
        self._tree_stats = Tree.Stats()
        self._stats = self._tree_stats

    def produce_shade(self) -> None:
        """Display the size of the shade: the height by the trunk width."""
        self._tree_stats.record_shade()
        print(f"Tree {self.name} now produces a shade of "
              f"{self.get_height():.1f}cm long and "
              f"{self.trunk_diameter:.1f}cm wide.")

    def show(self) -> None:
        """Display the plant, then the diameter of its trunk."""
        super().show()
        print(f" Trunk diameter: {self.trunk_diameter:.1f}cm")


class Vegetable(Plant):
    """A plant that gets more nutritious as it grows and ages.

    grow() adds 0.5, and age() adds 0.5 for each day.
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

    def age(self, days: int = 1) -> None:
        """Age like any plant, and become more nutritious."""
        super().age(days)
        self.nutritional_value += 0.5 * days

    def show(self) -> None:
        """Display the plant, then its season and nutritional value."""
        super().show()
        print(f" Harvest season: {self.harvest_season}")
        print(f" Nutritional value: {round(self.nutritional_value)}")


def display_statistics(plant: Plant) -> None:
    """Display the statistics of any kind of plant."""
    print(f"[statistics for {plant.name}]")
    plant.get_stats().display()


if __name__ == "__main__":
    print("=== Garden statistics ===")
    print("=== Check year-old")
    for days in (30, 400):
        print(f"Is {days} days more than a year? -> "
              f"{Plant.is_older_than_year(days)}")

    print("=== Flower")
    rose = Flower("Rose", 15.0, 10, "red", 8.0)
    rose.show()
    display_statistics(rose)
    print("[asking the rose to grow and bloom]")
    rose.grow()
    rose.bloom()
    rose.show()
    display_statistics(rose)

    print("=== Tree")
    oak = Tree("Oak", 200.0, 365, 5.0)
    oak.show()
    display_statistics(oak)
    print("[asking the oak to produce shade]")
    oak.produce_shade()
    display_statistics(oak)

    print("=== Seed")
    sunflower = Seed("Sunflower", 80.0, 45, "yellow", 42, 30.0)
    sunflower.show()
    print("[make sunflower grow, age and bloom]")
    sunflower.grow()
    sunflower.age(20)
    sunflower.bloom()
    sunflower.show()
    display_statistics(sunflower)

    print("=== Anonymous")
    unknown = Plant.anonymous()
    unknown.show()
    display_statistics(unknown)
