import typing as t


class I:
    num: int

    def __init__(self, num: int) -> None:
        self.num = num


class O:
    i: I

    def __init__(self, i: I) -> None:
        self.i = i


def main():
    x = 10
    x += 2
    print(f"{x=}")

    y: t.Final = 20
    y += 2

    print(f"{y=}")

    ints: t.Final[list[int]] = [1, 2, 3]
    ints.append(4)

    ints = [1, 2, 3, 4]

    double(ints)
    print(ints)

    o = O(I(42))
    print(o.i.num)
    inc_o(o)
    print(o.i.num)
    inc_i(o.i)
    print(o.i.num)


def double(nums: list[int]):
    for i in range(len(nums)):
        nums[i] *= 2


def inc_i(i: I):
    i.num += 1


def inc_o(o: O):
    o.i.num += 1


if __name__ == "__main__":
    main()
