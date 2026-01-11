Project 2: Maternal Mortality II
Author: Mohammed Ahmed
Date: 11/5/25

Overview:
This project analyzes maternal mortality data from a CSV file. 
The program provides several analysis options, including displaying the data, analyzing a single factor, 
generating a primary condition overview, and exploring multi-factor patterns.

Folders and Structure (for GitHub):
- src/        --> Contains the main C++ program files
    - main.cpp
- data/       --> Contains your CSV datasets
    - maternal_mortality.csv (or other datasets you use)
- Project2_Maternal_Mortality_II.txt (this file)
- README.md   --> Optional project summary
- .gitignore  --> Optional

Program Functionality:
1. Load CSV file
2. Display all data
3. Single Factor Analysis
   - Prompts for a factor
   - Counts unique values
   - Sorts and displays the results
4. Primary Condition Report
   - Pregnancy-related vs non-pregnancy-related overview
   - Display top-N categories if needed
5. Multi-Factor Pattern Exploration
   - Filter dataset by three factors and values
   - Find most frequent conditions

Code Overview:
- loadCSV(filename)                --> Reads CSV into a vector of vectors
- showAllData(dataset)             --> Prints the dataset
- getColumnIndex(headers,factor)   --> Finds column index by name
- tallyCategories(values,total)    --> Counts unique values and calculates percentages
- sortFactors(data,byName,ascending) --> Sorts FactorData by name or count
- isPregnancyCondition(condition)  --> Checks if condition is pregnancy-related
- firstNChars(str,n)               --> Returns first n characters of string
- analyzeSingleFactor(dataset)     --> Performs single factor analysis
- primaryConditionReport(dataset)  --> Displays pregnancy vs non-pregnancy overview
- multiFactorAnalysis(dataset)     --> Finds patterns across three factors
- main()                            --> Menu interface for program

Usage Instructions:
1. Compile main.cpp using your C++ compiler.
2. Run the executable.
3. Enter the name of the CSV dataset when prompted.
4. Choose from the menu options:
   - 1: Display Data
   - 2: Single Factor Analysis
   - 3: Primary Condition Overview
   - 4: Multi-factor Pattern Exploration
   - 5: Exit Program

Notes:
- The program handles basic CSV parsing.
- Sorting is done using insertion sort.
- Percentages are calculated to one decimal place.
- Pregnancy-related conditions are detected if the condition starts with 'O'.
