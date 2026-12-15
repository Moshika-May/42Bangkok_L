import sys


def ft_command_quest() -> None:
    argc = len(sys.argv)
    print("=== Command Quest ===")
    print("Program name:", sys.argv[0])
    if argc < 2:
        print("No arguments provided!")
    else:
        print(f"Arguments received: {argc - 1}")
        i = 1
        while i < argc:
            print(f"Argument {i}: {sys.argv[i]}")
            i += 1
    print(f"Total arguments: {argc}")


if __name__ == "__main__":
    ft_command_quest()
