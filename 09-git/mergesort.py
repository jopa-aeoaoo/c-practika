from heapq import merge


def merge_sort2(m):
    """Sort list, using two part merge sort"""
    if len(m) <= 1:
        return m

    middle = len(m) // 2
    left = m[:middle]
    right = m[middle:]

    right = merge_sort2(right)
    left = merge_sort2(left)

    return list(merge(right, left))


def merge_sort4(m):
    """Sort list, using four part merge sort"""
    if len(m) <= 4:
        return sorted(m)

    middle = len(m) // 2
    left_middle = middle // 2
    right_middle = middle + left_middle

    first = m[:left_middle]
    second = m[left_middle:middle]
    third = m[middle:right_middle]
    last = m[right_middle:]

    first = merge_sort4(first)
    second = merge_sort4(second)
    third = merge_sort4(third)
    last = merge_sort4(last)

    return list(merge(first, second, third, last))


if __name__ == "__main__":
    print(merge_sort2([3, 1, 2]))
    print(merge_sort4([4, 2, 0, 7, 1, 3]))
