# Maternal Mortality Analysis, Part 2

I wrote this program for UIC CS 141. It is part 2 of my maternal mortality analysis.

## What the program does

The program loads a CSV file of maternal mortality records and then shows a menu. I can display the full dataset, analyze one column, look at the primary condition, or search for a pattern across three factors.

The CSV header row names the columns: `resident_status`, `education`, `month_of_death`, `age_recode`, `place_of_death`, `martial_status`, `manner_of_death`, `race`, `occupation`, and `condition_1`.

After the file loads, the menu options are:

1. Display data. Prints every row, including the header.
2. Single Factor Analysis. Asks for a column name, then whether to sort by category or by record count, and whether the order should be ascending or descending. It prints each unique value with its count and percentage.
3. Primary Condition Overview. Uses the `condition_1` column. I can show how many records are pregnancy-related versus non-pregnancy-related, or list the top N condition codes. A code counts as pregnancy-related when it starts with `O`. Top N groups codes by their first three characters.
4. Multi-factor Pattern Exploration. Asks for three column names and a value for each. It keeps only the rows that match all three, then reports the most frequent `condition_1` code among those rows, using the first three characters of the code.
5. Exit the Program.

If the file cannot be opened, or if it has no data rows, the program prints an error and stops.

## Data files

The three CSV files sit in the repository root next to `main.cpp`. They use the same columns and differ in size:

- `small_data.csv` has 10 records. I use it for a quick check.
- `medium_data.csv` has 200 records.
- `large_data.csv` has 1101 records.

## How to build and run

From the repository root:

```
g++ main.cpp -o mm2 && ./mm2
```

When the program asks for a file name, enter one of the CSV files, for example `small_data.csv`. Then pick a menu option.

## Coursework

This is UIC CS 141 coursework.
