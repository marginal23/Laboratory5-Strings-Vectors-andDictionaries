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
  constexpr int maxCount = 100;
  constexpr int maxAbsValue = 1000;
  constexpr size_t maxTextLength = 200;
  constexpr int maxAsciiCode = 127;

  string partLetter;

  cout << "Enter the part letter (A, B, C, D): ";
  if (!getline(cin, partLetter)) {
    cout << "INVALID\n";
    return 1;
  }

  if (partLetter == "A") {
    string text;
    string result;
    unsigned char symbol;

    cout << "Enter the text: ";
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

    for (size_t symbolIndex = 0; symbolIndex < text.size(); ++symbolIndex) {
      symbol = text[symbolIndex];
      result += tolower(symbol);
    }

    if (result.empty()) {
      cout << "EMPTY\n";
    } else {
      cout << result << "\n";
    }
  } else if (partLetter == "B") {
    int count;
    int value;
    vector<int> values;
    vector<int> reversedValues;

    cout << "Enter the number of elements: ";
    if (!(cin >> count) || count < 0 || count > maxCount) {
      cout << "INVALID\n";
      return 1;
    }

    cout << "Enter the elements: ";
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
    int count;
    string key;
    int value;
    string queryKey;
    int increment;
    map<string, int> values;
    map<string, int>::iterator valueIterator;

    cout << "Enter the number of pairs: ";
    if (!(cin >> count) || count < 0 || count > maxCount) {
      cout << "INVALID\n";
      return 1;
    }

    cout << "Enter the pairs (key value): ";
    for (int pairIndex = 0; pairIndex < count; ++pairIndex) {
      if (!(cin >> key >> value) || value < -maxAbsValue || value > maxAbsValue) {
        cout << "INVALID\n";
        return 1;
      }

      values[key] = value;
    }

    cout << "Enter the key and the increment: ";
    if (!(cin >> queryKey >> increment)) {
      cout << "INVALID\n";
      return 1;
    }

    if (increment < -maxAbsValue || increment > maxAbsValue) {
      cout << "INVALID\n";
      return 1;
    }

    values[queryKey] += increment;

    for (valueIterator = values.begin(); valueIterator != values.end(); ++valueIterator) {
      cout << valueIterator->first << " " << valueIterator->second << "\n";
    }
  } else if (partLetter == "D") {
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
    bool hasSingleAtSign;
    bool hasTextAroundAtSign;
    int atSignCount;
    size_t atSignPosition;

    cout << "Enter the number of records: ";
    if (!(cin >> count) || count < 0 || count > maxCount) {
      cout << "INVALID\n";
      return 1;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Enter the name and the email of each record on separate lines:\n";
    for (int recordIndex = 0; recordIndex < count; ++recordIndex) {
      if (!getline(cin, name) || !getline(cin, email)) {
        cout << "INVALID\n";
        return 1;
      }

      records.push_back({ { "name", name }, { "email", email } });
    }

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

      hasSingleAtSign = atSignCount == 1;
      hasTextAroundAtSign = atSignPosition > 0 && atSignPosition < email.size() - 1;
      if (!hasSingleAtSign || !hasTextAroundAtSign || hasSpace) {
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
