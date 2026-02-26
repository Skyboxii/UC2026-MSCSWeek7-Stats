"""
Python Statistics Calculator - Object-Oriented Paradigm
"""


class StatisticsCalculator:
    """
    A class for calculating basic statistics (mean, median, mode)
    on a list of integers using an object-oriented approach.
    """

    def __init__(self, data: list[int]):
        """
        Initialize the calculator with a list of integers.

        Args:
            data: A list of integers to analyze.
        """
        if not data:
            raise ValueError("Data list cannot be empty.")
        self._data = list(data)  # Encapsulate a copy of the data

    @property
    def data(self) -> list[int]:
        """Read-only access to the underlying data."""
        return list(self._data)

    def mean(self) -> float:
        """
        Calculate the arithmetic mean of the data.

        Returns:
            The mean as a float.
        """
        return sum(self._data) / len(self._data)

    def median(self) -> float:
        """
        Calculate the median (middle value) of the sorted data.

        Returns:
            The median as a float.
        """
        sorted_data = sorted(self._data)
        n = len(sorted_data)
        mid = n // 2
        if n % 2 == 1:
            return float(sorted_data[mid])
        else:
            return (sorted_data[mid - 1] + sorted_data[mid]) / 2.0

    def mode(self) -> list[tuple[int, int]]:
        """
        Calculate the mode(s) – the most frequently occurring value(s).

        Returns:
            A sorted list of (value, frequency) tuples for all modes.
        """
        frequency: dict[int, int] = {}
        for value in self._data:
            frequency[value] = frequency.get(value, 0) + 1

        max_freq = max(frequency.values())
        modes = [(v, c) for v, c in frequency.items() if c == max_freq]
        return sorted(modes, key=lambda x: x[0])

    def summary(self) -> str:
        """
        Return a formatted summary of all statistics.

        Returns:
            A multi-line string summary.
        """
        modes = self.mode()
        mode_str = ", ".join(f"{v} (freq: {c})" for v, c in modes)
        lines = [
            "=== Python Statistics Calculator (Object-Oriented) ===",
            f"Data: {self._data}",
            "",
            f"Mean:    {self.mean():.2f}",
            f"Median:  {self.median():.2f}",
            f"Mode(s): {mode_str}",
        ]
        return "\n".join(lines)


if __name__ == "__main__":
    sample_data = [4, 1, 2, 2, 3, 5, 3, 3, 7, 8, 1]
    calc = StatisticsCalculator(sample_data)
    print(calc.summary())