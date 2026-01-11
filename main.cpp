// Project 2: Maternal Mortality II
// Mohammed Ahmed
// Date: 11/5/25
// This program loads a maternal mortality dataset from a CSV file and provides a menu for analysis.

#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <iomanip>

using namespace std;

struct FactorData {
    string name;
    int count;
    double percentage;
};

// Function declarations
vector<vector<string>> loadCSV(const string& filename);
void showAllData(const vector<vector<string>>& dataset);
int getColumnIndex(const vector<string>& headers, const string& factor);
vector<FactorData> tallyCategories(const vector<string>& values, int total);
void sortFactors(vector<FactorData>& data, bool byName, bool ascending);
void analyzeSingleFactor(const vector<vector<string>>& dataset);
bool isPregnancyCondition(const string& condition);
string firstNChars(const string& str, int n);
void primaryConditionReport(const vector<vector<string>>& dataset);
void multiFactorAnalysis(const vector<vector<string>>& dataset);

// Load the CSV file
vector<vector<string>> loadCSV(const string& filename) {
    vector<vector<string>> dataset;
    ifstream file(filename);
    if (!file) {
        cerr << "Error: could not open file '" << filename << "'." << endl;
        return dataset;
    }

    string line;
    while (getline(file, line)) {
        vector<string> row;
        stringstream ss(line);
        string cell;
        while (getline(ss, cell, ',')) row.push_back(cell);
        dataset.push_back(row);
    }
    file.close();
    return dataset;
}

// Display all data
void showAllData(const vector<vector<string>>& dataset) {
    for (const auto& row : dataset) {
        for (int i = 0; i < row.size(); i++) {
            cout << row[i];
            if (i < row.size() - 1) cout << ",";
        }
        cout << endl;
    }
}

// Get column index by name
int getColumnIndex(const vector<string>& headers, const string& factor) {
    for (int i = 0; i < headers.size(); i++) {
        if (headers[i] == factor) return i;
    }
    return -1; // Not found
}

// Count unique items in a vector
vector<FactorData> tallyCategories(const vector<string>& values, int total) {
    vector<string> categories;
    vector<int> counts;

    for (const string& val : values) {
        bool found = false;
        for (int i = 0; i < categories.size(); i++) {
            if (categories[i] == val) {
                counts[i]++;
                found = true;
                break;
            }
        }
        if (!found) {
            categories.push_back(val);
            counts.push_back(1);
        }
    }

    vector<FactorData> results;
    for (int i = 0; i < categories.size(); i++) {
        results.push_back({categories[i], counts[i], static_cast<double>(counts[i]) / total * 100.0});
    }
    return results;
}

// Sort factors using insertion sort
void sortFactors(vector<FactorData>& data, bool byName, bool ascending) {
    for (int i = 1; i < data.size(); i++) {
        FactorData key = data[i];
        int j = i - 1;

        while (j >= 0) {
            bool swapCondition = byName
                                 ? (ascending ? data[j].name > key.name : data[j].name < key.name)
                                 : (ascending ? data[j].count > key.count : data[j].count < key.count);

            if (!swapCondition) break;

            data[j + 1] = data[j];
            j--;
        }
        data[j + 1] = key;
    }
}

// Check if a condition is pregnancy-related
bool isPregnancyCondition(const string& condition) {
    if (condition.empty()) return false;
    return condition[0] == 'O';
}

// Get first N characters of a string
string firstNChars(const string& str, int n) {
    return str.length() <= n ? str : str.substr(0, n);
}

// Single factor analysis
void analyzeSingleFactor(const vector<vector<string>>& dataset) {
    string factor;
    cout << "Enter the factor name: ";
    cin >> factor;

    int col = getColumnIndex(dataset[0], factor);
    if (col == -1) {
        cout << "Factor not found!" << endl;
        return;
    }

    int viewOpt, sortOpt;
    cout << "How do you want to view the results?" << endl;
    cout << "1) By category" << endl;
    cout << "2) By record count" << endl;
    cout << "Your choice: ";
    cin >> viewOpt;

    cout << "What sort order do you want to display?" << endl;
    cout << "1) Ascending" << endl;
    cout << "2) Descending" << endl;
    cout << "Your choice: ";
    cin >> sortOpt;

    vector<string> factorValues;
    for (int i = 1; i < dataset.size(); i++) factorValues.push_back(dataset[i][col]);

    vector<FactorData> results = tallyCategories(factorValues, dataset.size() - 1);
    sortFactors(results, (viewOpt == 1), (sortOpt == 1));

    cout << "Single Factor Analysis: " << factor << endl;
    cout << left << setw(12) << "Category" << setw(10) << "Count" << setw(10) << "Ratio(%)" << endl;
    for (const auto& item : results) {
        if (item.count > 0) {
            cout << left << setw(12) << item.name
                 << setw(10) << item.count
                 << setw(10) << fixed << setprecision(1) << item.percentage << endl;
        }
    }
}

// Primary condition overview
void primaryConditionReport(const vector<vector<string>>& dataset) {
    int choice;
    cout << "Primary Condition Menu:" << endl;
    cout << "1) Display Overview" << endl;
    cout << "2) Display Top-N Categories" << endl;
    cout << "Your Choice: ";
    cin >> choice;

    int conditionCol = getColumnIndex(dataset[0], "condition_1");
    if (conditionCol == -1) {
        cout << "condition_1 column not found!" << endl;
        return;
    }

    if (choice == 1) {
        int pregnancyCount = 0;
        int nonPregnancyCount = 0;
        int total = dataset.size() - 1;

        for (int i = 1; i < dataset.size(); i++) {
            if (isPregnancyCondition(dataset[i][conditionCol])) {
                pregnancyCount++;
            } else {
                nonPregnancyCount++;
            }
        }

        cout << left << setw(25) << "Condition_1 Type" << setw(10) << "Count" << setw(10) << "Ratio(%)" << endl;
        cout << left << setw(25) << "Pregnancy-related"
             << setw(10) << pregnancyCount
             << setw(10) << fixed << setprecision(1) << (pregnancyCount * 100.0 / total) << endl;
        cout << left << setw(25) << "Non-pregnancy-related"
             << setw(10) << nonPregnancyCount
             << setw(10) << fixed << setprecision(1) << (nonPregnancyCount * 100.0 / total) << endl;

    } else if (choice == 2) {
        cout << "Enter number of top categories: ";
        int n;
        cin >> n;

        vector<string> categories;
        for (int i = 1; i < dataset.size(); i++) {
            string code = firstNChars(dataset[i][conditionCol], 3);
            categories.push_back(code);
        }

        vector<FactorData> results = tallyCategories(categories, dataset.size() - 1);
        sortFactors(results, false, false);

        if (results.empty()) {
            cout << "No results found." << endl;
            return;
        }

        cout << left << setw(10) << "Category" << setw(10) << "Count" << setw(10) << "Ratio(%)" << endl;
        int displayCount = (n < results.size()) ? n : results.size();
        for (int i = 0; i < displayCount; i++) {
            cout << left << setw(10) << results[i].name
                 << setw(10) << results[i].count
                 << setw(10) << fixed << setprecision(1) << results[i].percentage << endl;
        }
    }
}

// Multi-factor pattern exploration
void multiFactorAnalysis(const vector<vector<string>>& dataset) {
    string factor1, factor2, factor3;
    string value1, value2, value3;

    cout << "Enter first factor name: ";
    cin >> factor1;
    cout << "Value to search for: ";
    cin >> value1;

    cout << "Enter second factor name: ";
    cin >> factor2;
    cout << "Value to search for: ";
    cin >> value2;

    cout << "Enter third factor name: ";
    cin >> factor3;
    cout << "Value to search for: ";
    cin >> value3;

    int col1 = getColumnIndex(dataset[0], factor1);
    int col2 = getColumnIndex(dataset[0], factor2);
    int col3 = getColumnIndex(dataset[0], factor3);
    int conditionCol = getColumnIndex(dataset[0], "condition_1");

    if (col1 == -1 || col2 == -1 || col3 == -1 || conditionCol == -1) {
        cout << endl << "Factor not found!" << endl;
        return;
    }

    vector<string> matchingConditions;
    for (int i = 1; i < dataset.size(); i++) {
        if (dataset[i][col1] == value1 && dataset[i][col2] == value2 && dataset[i][col3] == value3) {
            string code = firstNChars(dataset[i][conditionCol], 3);
            matchingConditions.push_back(code);
        }
    }

    if (matchingConditions.empty()) {
        cout << "No records match this combination. Please try again." << endl;
        return;
    }

    vector<FactorData> results = tallyCategories(matchingConditions, matchingConditions.size());
    sortFactors(results, false, false);

    int maxCount = results[0].count;
    cout << endl << "Most frequent condition(s) in filtered data:" << endl;
    for (const auto& item : results) {
        if (item.count == maxCount) {
            cout << item.name << " occurs in " << item.count << " of " << matchingConditions.size() << " matching records." << endl;
        }
    }
}

// Main menu
int main() {
    string filename;
    cout << "Project 2: Maternal Mortality II" << endl;
    cout << "Enter a file name you want to use: ";
    cin >> filename;

    vector<vector<string>> dataset = loadCSV(filename);
    if (dataset.empty() || dataset.size() <= 1) {
        cout << "Error: File '" << filename << "' not found or is empty." << endl;
        return 1;
    }

    int choice;
    do {
        cout << "Which option would you like?" << endl;
        cout << "  1. Display data" << endl;
        cout << "  2. Single Factor Analysis" << endl;
        cout << "  3. Primary Condition Overview" << endl;
        cout << "  4. Multi-factor Pattern Exploration" << endl;
        cout << "  5. Exit the Program" << endl;
        cout << "Your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                showAllData(dataset);
                break;
            case 2:
                analyzeSingleFactor(dataset);
                break;
            case 3:
                primaryConditionReport(dataset);
                break;
            case 4:
                multiFactorAnalysis(dataset);
                break;
            case 5:
                cout << "Program exited." << endl;
                break;
            default:
                cout << "Invalid choice!" << endl;
        }
    } while (choice != 5);

    return 0;
}
