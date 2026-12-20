#pragma once
#include "library.h"
#include <cstdlib>
#include <limits>

class Menu {
public:
  explicit Menu(Library &lib) : lib(lib) {}

  void run() {
    int choice = -1;
    while (choice != 0) {
      showOptions();
      choice = readInt("Choice: ");
      cout << endl;
      switch (choice) {
      case 1:
        addItem();
        break;
      case 2:
        addMember();
        break;
      case 3:
        borrow();
        break;
      case 4:
        giveBack();
        break;
      case 5:
        lib.printAll();
        break;
      case 6:
        search();
        break;
      case 7:
        lib.printMembers();
        break;
      case 8:
        lib.printOverdue();
        break;
      case 9:
        advance();
        break;
      case 0:
        cout << "Goodbye\n";
        break;
      default:
        cout << "Invalid choice\n";
      }
      cout << endl;
    }
  }

private:
  Library &lib;

  void showOptions() const {
    cout << "=== Library (day " << lib.getToday() << ") ===\n"
         << "1. Add item\n2. Register member\n3. Borrow\n4. Return\n"
         << "5. List items\n6. Search\n7. List members\n"
         << "8. Overdue loans\n9. Advance days\n0. Exit\n";
  }

  void addItem() {
    cout << "Type: 1) Book  2) Magazine  3) DVD\n";
    int type = readInt("Type: ");
    if (type < 1 || type > 3) {
      cout << "Invalid type\n";
      return;
    }
    int id = readInt("Item id: ");
    string title = readLine("Title: ");
    bool ok = false;
    if (type == 1) {
      string author = readLine("Author: ");
      ok = lib.addItem(make_unique<Book>(id, title, author));
    } else if (type == 2) {
      int issue = readInt("Issue number: ");
      ok = lib.addItem(make_unique<Magazine>(id, title, issue));
    } else {
      int minutes = readInt("Minutes: ");
      ok = lib.addItem(make_unique<DVD>(id, title, minutes));
    }
    cout << (ok ? "Item added\n" : "Could not add (duplicate id or full)\n");
  }

  void addMember() {
    cout << "Type: 1) Member  2) Student  3) Teacher\n";
    int type = readInt("Type: ");
    if (type < 1 || type > 3) {
      cout << "Invalid type\n";
      return;
    }
    int id = readInt("Member id: ");
    string name = readLine("Name: ");
    bool ok = false;
    if (type == 1)
      ok = lib.addMember(make_unique<Member>(id, name));
    else if (type == 2)
      ok = lib.addMember(make_unique<Student>(id, name));
    else
      ok = lib.addMember(make_unique<Teacher>(id, name));
    cout << (ok ? "Member added\n" : "Could not add (duplicate id or full)\n");
  }

  void borrow() {
    int memberId = readInt("Member id: ");
    int itemId = readInt("Item id: ");
    cout << toString(lib.borrow(memberId, itemId)) << endl;
  }

  void giveBack() {
    int itemId = readInt("Item id: ");
    double fee = lib.returnItem(itemId);
    if (fee < 0)
      cout << "That item is not on loan\n";
    else
      cout << "Returned. Late fee: " << fee << endl;
  }

  void search() {
    string text = readLine("Search text: ");
    lib.search(text);
  }

  void advance() {
    int n = readInt("Days to advance: ");
    if (n < 0) {
      cout << "Must be positive\n";
      return;
    }
    lib.advanceDays(n);
    cout << "Now day " << lib.getToday() << endl;
  }

  int readInt(const string &prompt) {
    int x;
    while (true) {
      cout << prompt;
      if (cin >> x) {
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return x;
      }
      if (cin.eof())
        exit(0);
      cin.clear();
      cin.ignore(numeric_limits<streamsize>::max(), '\n');
      cout << "Please enter a number.\n";
    }
  }

  string readLine(const string &prompt) {
    cout << prompt;
    string s;
    getline(cin, s);
    return s;
  }
};