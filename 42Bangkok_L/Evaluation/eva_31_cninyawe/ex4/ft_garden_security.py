class Plant:
    """A plant whose height and age can never become negative.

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


if __name__ == "__main__":
    print("=== Garden Security System ===")
    rose = Plant("Rose", 15.0, 10)
    print("Plant created:", end=" ")
    rose.show()
    rose.set_height(25)
    rose.set_age(30)
    rose.set_height(-5)
    rose.set_age(-3)
    print("Current state:", end=" ")
    rose.show()
