#pragma once
#include <string>
#include <utility>
using namespace std;

class Member {
public:
  Member(int id, string name, int maxloans = 3)
      : id(id), name(name), maxloans(maxloans) {}
  virtual ~Member() = default;

  int getId() const { return id; }
  const string &getName() const { return name; }
  int getLoanCount() const { return loancount; }
  virtual int getMaxLoans() const { return maxloans; }
  virtual string getType() const { return "Member"; }
  bool canBorrow() const { return loancount < getMaxLoans(); }
  void addLoan() { loancount++; }
  void removeLoan() {
    if (loancount > 0)
      loancount--;
  }

private:
  int id;
  string name;
  int maxloans;
  int loancount = 0;
};

class Student : public Member {
public:
  Student(int id, string name) : Member(id, move(name)) {}
  int getMaxLoans() const override { return 5; }
  string getType() const override { return "Student"; }
};

class Teacher : public Member {
public:
  Teacher(int id, string name) : Member(id, move(name)) {}
  int getMaxLoans() const override { return 10; }
  string getType() const override { return "Teacher"; }
};