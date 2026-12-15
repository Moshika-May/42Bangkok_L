import random


def ft_data_alchemist() -> None:
    players = [
            'Alice', 'bob', 'Charlie', 'dylan', 'Emma', 'Gregory', 'john',
            'kevin', 'Liam'
            ]

    print("=== Game Data Alchemist ===")
    print(f"\nInitial list of players: {players}")
    all_cap = [name.capitalize() for name in players]
    print(f"New list with all names capitalized: {all_cap}")
    og_cap = [name for name in players if name[0].isupper()]
    print(f"New list of capitalized names only: {og_cap}\n")

    dict_cap = {name: random.randrange(1, 1000) for name in all_cap}
    print(f"Score dict: {dict_cap}")
    average = round((sum(dict_cap.values()) / len(dict_cap)), 2)
    print(f"Score average is {average}")
    above_avg = {name: score for name, score in dict_cap.items()
                 if score > average}
    print(f"High scores: {above_avg}")


if __name__ == "__main__":
    ft_data_alchemist()
