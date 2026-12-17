class Plant:
    """A plant that is ready to use as soon as it is created."""

    def __init__(self, name: str, height: float, days_old: int,
                 growth_rate: float = 1.0) -> None:
        """Create a plant with its starting values."""
        self.name = name
        self.height = height
        self.days_old = days_old
        self.growth_rate = growth_rate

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
    plants = [
        Plant("Rose", 25.0, 30, 0.8),
        Plant("Oak", 200.0, 365, 0.1),
        Plant("Cactus", 5.0, 90, 0.05),
        Plant("Sunflower", 80.0, 45, 2.5),
        Plant("Fern", 15.0, 120, 0.3),
    ]
    print("=== Plant Factory Output ===")
    for plant in plants:
        print("Created:", end=" ")
        plant.show()
