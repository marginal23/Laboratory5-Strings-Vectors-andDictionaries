/******************************************************************
* Автор:   Сатин Владимир                                         *
* Группа:  ПИ-261                                                 *
* Задание: Лабораторная работа 5: строки, векторы и словари в C++ *
* Вариант: 10                                                     *
******************************************************************/

#include <cctype>
#include <iostream>
#include <limits>
#include <map>
#include <string>
#include <vector>

using namespace std;

int main() {
  // Limits from the general rules of the variants
  const int maxCount = 100;
  const int maxAbsValue = 1000;
  const size_t maxTextLength = 200;
  const int maxAsciiCode = 127;

  string partLetter;
  if (!getline(cin, partLetter)) {
    cout << "INVALID\n";
    return 1;
  }

  if (partLetter == "A") {
    // Part A: convert Latin letters to lower case
    string text;
    string result;
    unsigned char symbol;

    if (!getline(cin, text) || text.size() > maxTextLength) {
      cout << "INVALID\n";
      return 1;
    }

    for (size_t symbolIndex = 0; symbolIndex < text.size(); ++symbolIndex) {
      symbol = text[symbolIndex];
      if (symbol > maxAsciiCode) {
        cout << "INVALID\n";
        return 1;
      }
    }

    // The answer is built in a new string, the source text stays the same
    for (size_t symbolIndex = 0; symbolIndex < text.size(); ++symbolIndex) {
      symbol = text[symbolIndex];
      result += (char)tolower(symbol);
    }

    if (result.empty()) {
      cout << "EMPTY\n";
    } else {
      cout << result << "\n";
    }
  } else if (partLetter == "B") {
    // Part B: print the elements in reverse order
    int count;
    int value;
    vector<int> values;
    vector<int> reversedValues;

    if (!(cin >> count) || count < 0 || count > maxCount) {
      cout << "INVALID\n";
      return 1;
    }

    for (int valueIndex = 0; valueIndex < count; ++valueIndex) {
      if (!(cin >> value) || value < -maxAbsValue || value > maxAbsValue) {
        cout << "INVALID\n";
        return 1;
      }

      values.push_back(value);
    }

    for (int valueIndex = count - 1; valueIndex >= 0; --valueIndex) {
      reversedValues.push_back(values[valueIndex]);
    }

    if (reversedValues.empty()) {
      cout << "EMPTY\n";
    } else {
      for (size_t valueIndex = 0; valueIndex < reversedValues.size(); ++valueIndex) {
        if (valueIndex > 0) {
          cout << " ";
        }

        cout << reversedValues[valueIndex];
      }

      cout << "\n";
    }
  } else if (partLetter == "C") {
    // Part C: add the increment to the value of the key
    int count;
    string key;
    int value;
    string queryKey;
    int increment;
    map<string, int> values;
    map<string, int>::iterator valueIterator;

    if (!(cin >> count) || count < 0 || count > maxCount) {
      cout << "INVALID\n";
      return 1;
    }

    for (int pairIndex = 0; pairIndex < count; ++pairIndex) {
      if (!(cin >> key >> value) || value < -maxAbsValue || value > maxAbsValue) {
        cout << "INVALID\n";
        return 1;
      }

      // A repeated key keeps the last value
      values[key] = value;
    }

    if (!(cin >> queryKey >> increment)) {
      cout << "INVALID\n";
      return 1;
    }

    if (increment < -maxAbsValue || increment > maxAbsValue) {
      cout << "INVALID\n";
      return 1;
    }

    // Operator [] adds a missing key with the value 0
    values[queryKey] += increment;

    // A map has no indexes, so it is walked with an iterator in key order
    for (valueIterator = values.begin(); valueIterator != values.end(); ++valueIterator) {
      cout << valueIterator->first << " " << valueIterator->second << "\n";
    }
  } else if (partLetter == "D") {
    // Part D: names of the owners of broken addresses
    int count;
    string name;
    string email;
    string field;
    unsigned char symbol;
    vector<map<string, string>> records;
    map<string, string> record;
    map<string, string>::iterator fieldIterator;
    vector<string> result;
    bool isValid;
    bool hasSpace;
    bool isEmailValid;
    bool hasTextAroundAtSign;
    int atSignCount;
    size_t atSignPosition;

    if (!(cin >> count) || count < 0 || count > maxCount) {
      cout << "INVALID\n";
      return 1;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    for (int recordIndex = 0; recordIndex < count; ++recordIndex) {
      if (!getline(cin, name) || !getline(cin, email)) {
        cout << "INVALID\n";
        return 1;
      }

      records.push_back({{"name", name}, {"email", email}});
    }

    // All fields are checked before any name is printed
    isValid = true;
    for (size_t recordIndex = 0; recordIndex < records.size(); ++recordIndex) {
      record = records[recordIndex];
      for (fieldIterator = record.begin(); fieldIterator != record.end(); ++fieldIterator) {
        field = fieldIterator->second;
        if (field.empty() || field.size() > maxTextLength) {
          isValid = false;
        } else if (field.front() == ' ' || field.back() == ' ') {
          isValid = false;
        }

        for (size_t symbolIndex = 0; symbolIndex < field.size(); ++symbolIndex) {
          symbol = field[symbolIndex];
          if (symbol > maxAsciiCode) {
            isValid = false;
          }
        }
      }
    }

    if (!isValid) {
      cout << "INVALID\n";
      return 1;
    }

    for (size_t recordIndex = 0; recordIndex < records.size(); ++recordIndex) {
      email = records[recordIndex].at("email");
      atSignCount = 0;
      atSignPosition = 0;
      hasSpace = false;
      for (size_t symbolIndex = 0; symbolIndex < email.size(); ++symbolIndex) {
        if (email[symbolIndex] == '@') {
          ++atSignCount;
          atSignPosition = symbolIndex;
        }

        if (email[symbolIndex] == ' ') {
          hasSpace = true;
        }
      }

      isEmailValid = atSignCount == 1 && !hasSpace;
      hasTextAroundAtSign = atSignPosition > 0 && atSignPosition < email.size() - 1;
      if (!isEmailValid || !hasTextAroundAtSign) {
        result.push_back(records[recordIndex].at("name"));
      }
    }

    if (result.empty()) {
      cout << "EMPTY\n";
    } else {
      for (size_t nameIndex = 0; nameIndex < result.size(); ++nameIndex) {
        cout << result[nameIndex] << "\n";
      }
    }
  } else {
    cout << "INVALID\n";
    return 1;
  }

  return 0;
}
