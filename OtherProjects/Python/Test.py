def main():
    program: str = "acc = 2026\n"
    with open("../../Resources/Misc/input11.txt", "r") as f:
        for line in f:
            index = line.find("if ")

            if_expression = line[index:].strip() + ": " if index != -1 else ""
            math_expression = line[:index] if index != -1 else line

            program += if_expression + math_expression + "\n"

    program += "print(acc)"
    #print(program)
    exec(program)

if __name__ == '__main__':
    main()

    13059437
    13059428