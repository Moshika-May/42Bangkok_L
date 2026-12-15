import math


def get_player_pos() -> tuple:
    while True:
        iput = input("Enter new coordinates as floats in format 'x,y,z': ")
        try:
            sx, sy, sz = iput.split(",")
        except ValueError:
            print("Invalid syntax")
            continue

        coords: tuple[float, ...] = ()
        valid = True
        try:
            for part in (sx, sy, sz):
                coords += (float(part),)
        except ValueError as err:
            print(f"Error on parameter '{part.strip()}': {err}")
            valid = False
            continue
        if valid:
            return (coords)


def distance(p1: tuple, p2: tuple) -> float:
    x1, y1, z1 = p1
    x2, y2, z2 = p2
    return math.sqrt((x2 - x1) ** 2 + (y2 - y1) ** 2 + (z2 - z1) ** 2)


def main() -> None:
    print("=== Game Coordinate System ===")
    print()
    print("Get a first set of coordinates")
    first = get_player_pos()
    x, y, z = first
    print(f"Got a first tuple: {first}")
    print(f"It includes: X={x}, Y={y}, Z={z}")
    print(f"Distance to center: {round(distance((0, 0, 0), first), 4)}")
    print()
    print("Get a second set of coordinates")
    second = get_player_pos()
    print(f"Distance to center: {round(distance(first, second), 4)}")


if __name__ == "__main__":
    main()
