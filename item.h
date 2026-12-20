#pragma once
#include <string>
#include <utility>
using namespace std;
class Item {
public:
  Item(int id, string title) : id(id), title(move(title)) {}
  virtual ~Item() = default;

  virtual int loanPeriodDays() const = 0;
  virtual double lateFeePerDay() const = 0;
  virtual string describe() const = 0;

  int getId() const { return id; }
  const string &getTitle() const { return title; }
  bool isavailable() const { return available; }
  void setavailable(bool a) { available = a; }

private:
  int id;
  string title;
  bool available = true;
};

class Book : public Item {
public:
  Book(int id, string title, string author)
      : Item(id, move(title)), author(move(author)) {}

  int loanPeriodDays() const override { return 14; }
  double lateFeePerDay() const override { return 0.5; }
  string describe() const override {
    return "Book : " + getTitle() + " by " + author;
  }

private:
  string author;
};

class Magazine : public Item {
public:
  Magazine(int id, string title, int issue)
      : Item(id, move(title)), issue(issue) {}

  int loanPeriodDays() const override { return 7; }
  double lateFeePerDay() const override { return 0.25; }
  string describe() const override {
    return "Magazine: " + getTitle() + " #" + to_string(issue);
  }

private:
  int issue;
};

class DVD : public Item {
public:
  DVD(int id, string title, int minutes) : Item(id, title), minutes(minutes) {}
  int loanPeriodDays() const override { return 3; }
  double lateFeePerDay() const override { return 1.0; }
  string describe() const override {
    return "DVD: " + getTitle() + "(" + to_string(minutes) + " min)";
  }

private:
  int minutes;
};
