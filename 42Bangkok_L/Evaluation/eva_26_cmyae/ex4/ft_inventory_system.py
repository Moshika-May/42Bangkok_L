import sys


def ft_inventory_system() -> None:
    print("=== Inventory System Analysis ===\n")
    inventory: dict[str, int] = {}

    for arg in sys.argv[1:]:
        parts = arg.split(":")

        if len(parts) != 2 or (parts[0] == "" or parts[1] == ""):
            print(f"Error - invalid parameter '{arg}'")
            continue

        item, quan = parts
        if item in inventory:
            print(f"Redundant item '{item}' - discarding")
            continue

        try:
            qty = int(quan)
        except ValueError as err:
            print(f"Quantity error for '{item}': {err}")
            continue

        inventory.update({item: qty})

    print(f"\nGot inventory: {inventory}\n")

    items = list(inventory.keys())
    print(f"Item list: {items}\n")

    total = sum(inventory.values())
    print(f"Total quantity of the {len(items)} items: {total}")

    if total > 0:
        for item in items:
            pct = round(((inventory[item] / total) * 100.0), 1)
            print(f"Item {item} represents {pct}%")

    if len(items) > 0:
        values = list(inventory.values())
        m_item = items[0]
        m_value = values[0]
        l_item = items[0]
        l_value = values[0]

        for i in range(1, len(items)):
            c_item = items[i]
            c_value = values[i]

            if c_value > m_value:
                m_item = c_item
                m_value = c_value
            if c_value < l_value:
                l_item = c_item
                l_value = c_value
        print(f"\nItem most abundant: {m_item} with quantity {m_value}")
        print(f"Item least abundant: {l_item} with quantity {l_value}")

    inventory.update({"poison": 12})
    print(f"Updated inventory: {inventory}")


if __name__ == "__main__":
    ft_inventory_system()
