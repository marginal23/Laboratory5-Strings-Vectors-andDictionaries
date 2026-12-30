/***************************************
* Автор:   Сатин Владимир              *
* Группа:  ПИ-261                      *
* Задание: Строки, векторы и словари   *
* Вариант: 10                          *
***************************************/

#include <cctype>
#include <iostream>
#include <map>
#include <string>
#include <vector>

using namespace std;

int main() {
  constexpr size_t maxTextLength = 200;
  constexpr size_t maxKeyLength = 40;
  constexpr int maxCount = 100;
  constexpr int minValue = -1000;
  constexpr int maxValue = 1000;
  string partChoice;

  if (!getline(cin, partChoice)) {
    cout << "INVALID" << endl;
    return 1;
  }

  if (partChoice == "A") {
    char symbol;
    string text;
    string lowerText;

    if (!getline(cin, text) || text.size() > maxTextLength) {
      cout << "INVALID" << endl;
      return 1;
    }
    for (size_t symbolIndex = 0; symbolIndex < text.size(); ++symbolIndex) {
      if (text[symbolIndex] < 0) {
        cout << "INVALID" << endl;
        return 1;
      }
    }

    for (size_t symbolIndex = 0; symbolIndex < text.size(); ++symbolIndex) {
      symbol = tolower(text[symbolIndex]);
      lowerText += symbol;
    }

    if (lowerText.empty()) {
      cout << "EMPTY" << endl;
    } else {
      cout << lowerText << endl;
    }
  } else if (partChoice == "B") {
    int elementCount;
    int value;
    vector<int> values;
    vector<int> reversedValues;

    if (!(cin >> elementCount) || elementCount < 0 || elementCount > maxCount) {
      cout << "INVALID" << endl;
      return 1;
    }
    for (int elementIndex = 0; elementIndex < elementCount; ++elementIndex) {
      if (!(cin >> value) || value < minValue || value > maxValue) {
        cout << "INVALID" << endl;
        return 1;
      }
      values.push_back(value);
    }

    for (size_t elementIndex = 0; elementIndex < values.size(); ++elementIndex) {
      reversedValues.push_back(values[values.size() - 1 - elementIndex]);
    }

    if (reversedValues.empty()) {
      cout << "EMPTY" << endl;
    } else {
      for (size_t elementIndex = 0; elementIndex < reversedValues.size(); ++elementIndex) {
        if (elementIndex > 0) {
          cout << ' ';
        }
        cout << reversedValues[elementIndex];
      }
      cout << endl;
    }
  } else if (partChoice == "C") {
    int pairCount;
    int value;
    int increment;
    string key;
    string queryKey;
    string allKeys;
    map<string, int> dictionary;

    if (!(cin >> pairCount) || pairCount < 0 || pairCount > maxCount) {
      cout << "INVALID" << endl;
      return 1;
    }
    for (int pairIndex = 0; pairIndex < pairCount; ++pairIndex) {
      if (!(cin >> key >> value) || key.size() > maxKeyLength || value < minValue || value > maxValue) {
        cout << "INVALID" << endl;
        return 1;
      }
      dictionary[key] = value;
      allKeys += key;
    }
    if (!(cin >> queryKey >> increment) || queryKey.size() > maxKeyLength || increment < minValue || increment > maxValue) {
      cout << "INVALID" << endl;
      return 1;
    }
    allKeys += queryKey;
    for (size_t symbolIndex = 0; symbolIndex < allKeys.size(); ++symbolIndex) {
      if (allKeys[symbolIndex] < 0) {
        cout << "INVALID" << endl;
        return 1;
      }
    }

    // A missing key is created with 0
    dictionary[queryKey] = dictionary[queryKey] + increment;

    for (const auto& entry : dictionary) {
      cout << entry.first << ' ' << entry.second << endl;
    }
  } else if (partChoice == "D") {
    int recordCount;
    int atCount;
    int spaceCount;
    string name;
    string email;
    string nameAndEmail;
    map<string, string> record;
    vector<map<string, string>> recordList;
    vector<string> wrongEmailOwners;

    if (!(cin >> recordCount) || recordCount < 0 || recordCount > maxCount) {
      cout << "INVALID" << endl;
      return 1;
    }
    // Skip the end of the line with the number
    getline(cin, name);
    for (int recordIndex = 0; recordIndex < recordCount; ++recordIndex) {
      if (!getline(cin, name) || !getline(cin, email)) {
        cout << "INVALID" << endl;
        return 1;
      }
      record["name"] = name;
      record["email"] = email;
      recordList.push_back(record);
    }

    // All records are checked before processing, so there is no partial result
    for (size_t recordIndex = 0; recordIndex < recordList.size(); ++recordIndex) {
      name = recordList[recordIndex]["name"];
      email = recordList[recordIndex]["email"];
      if (name.empty() || name.size() > maxTextLength || email.empty() || email.size() > maxTextLength) {
        cout << "INVALID" << endl;
        return 1;
      }
      if (name.front() == ' ' || name.back() == ' ' || email.front() == ' ' || email.back() == ' ') {
        cout << "INVALID" << endl;
        return 1;
      }
      nameAndEmail = name + email;
      for (size_t symbolIndex = 0; symbolIndex < nameAndEmail.size(); ++symbolIndex) {
        if (nameAndEmail[symbolIndex] < 0) {
          cout << "INVALID" << endl;
          return 1;
        }
      }
    }

    for (size_t recordIndex = 0; recordIndex < recordList.size(); ++recordIndex) {
      email = recordList[recordIndex]["email"];
      atCount = 0;
      spaceCount = 0;
      for (size_t symbolIndex = 0; symbolIndex < email.size(); ++symbolIndex) {
        if (email[symbolIndex] == '@') {
          ++atCount;
        }
        if (email[symbolIndex] == ' ') {
          ++spaceCount;
        }
      }
      if (atCount != 1 || spaceCount > 0 || email.front() == '@' || email.back() == '@') {
        wrongEmailOwners.push_back(recordList[recordIndex]["name"]);
      }
    }

    if (wrongEmailOwners.empty()) {
      cout << "EMPTY" << endl;
    } else {
      for (size_t ownerIndex = 0; ownerIndex < wrongEmailOwners.size(); ++ownerIndex) {
        cout << wrongEmailOwners[ownerIndex] << endl;
      }
    }
  } else {
    cout << "INVALID" << endl;
    return 1;
  }

  return 0;
}
