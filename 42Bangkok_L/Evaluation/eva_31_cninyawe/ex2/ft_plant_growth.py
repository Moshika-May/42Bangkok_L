class Plant:
    """A plant that grows and ages. Each plant grows at its own rate."""

    name: str
    height: float
    days_old: int
    growth_rate: float

    def show(self) -> None:
        """Display the plant on one line."""
        print(f"{self.name}: {self.height:.1f}cm, {self.days_old} days old")

    def grow(self) -> None:
        """Add one day of growth to the height."""
        self.height = round(self.height + self.growth_rate, 1)

    def age(self) -> None:
        """Make the plant one day older."""
        self.days_old += 1


if __name__ == "__main__":
    rose = Plant()
    rose.name = "Rose"
    rose.height = 25.0
    rose.days_old = 30
    rose.growth_rate = 0.8

    print("=== Garden Plant Growth ===")
    rose.show()
    start_height = rose.height
    for day in range(1, 8):
        rose.grow()
        rose.age()
        print(f"=== Day {day} ===")
        rose.show()
    print(f"Growth this week: {round(rose.height - start_height, 1)}cm")
