#!/usr/bin/env python


def solve(m: [str]) -> int:
    H = len(m)
    W = len(m[0])

    ans = 0

    for r in range(H):
        for c in range(W):
            if m[r][c] != '#':
                continue

            i = 1
            while i + c < W and i + r < H:
                if m[r][c + i] == '#' and m[r + i][c + i] == '#' and m[r + i][c] == '#':
                    ans += 1
                i += 1

    return ans


def solve2(m):
    H = len(m)
    W = len(m[0])

    ans = 0

    def is_outside(r, c):
        return r < 0 or c < 0 or r >= H or c >= W

    for r in range(H):
        for c in range(W):
            if m[r][c] != '#':
                continue

            for i in range(W - c):
                for j in range(1, W):
                    r1, c1 = r + i, c + j
                    if is_outside(r1, c1):
                        break

                    r2, c2 = r1 - j, c1 + i
                    if is_outside(r2, c2):
                        break

                    r3, c3 = r2 - i, c2 - j
                    if is_outside(r3, c3):
                        break

                    if m[r1][c1] == '#' and m[r2][c2] == '#' and m[r3][c3] == '#':
                        ans += 1

    return ans


def parse(fn):
    with open(fn) as f:
        return [ln.rstrip('\n') for ln in f]


if __name__ == '__main__':
    assert solve(["#.#.#", ".....", "#.#.#", ".....", "#.#.#"]) == 5

    m = parse("03.txt")
    print(solve(m))

    assert solve2(["..#..", ".....", "#...#", ".....", "..#.."]) == 1
    assert solve2(["#.###", ".##.#", "##.##", ".#.#.", ".##.#"]) == 5

    print(solve2(m))
