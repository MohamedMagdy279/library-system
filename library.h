#pragma once
#include "item.h"
#include "loan.h"
#include "member.h"
#include <iostream>
#include <memory>

using namespace std;

enum class BorrowResult {
  Ok,
  MemberNotFound,
  ItemNotFound,
  ItemNotAvailable,
  LimitReached,
  LoansFull,
};
inline string toString(BorrowResult r) {
  switch (r) {
  case BorrowResult::Ok:
    return "Borrowed";
  case BorrowResult::MemberNotFound:
    return "Member not found";
  case BorrowResult::ItemNotFound:
    return "item not found";
  case BorrowResult::ItemNotAvailable:
    return "Item already borrowed";
  case BorrowResult::LimitReached:
    return "Member reached loan limit";
  case BorrowResult::LoansFull:
    return "Loan storage full";
  }
  return "";
}

class Library {
public:
  bool addItem(unique_ptr<Item> item) {
    if (itemcount >= MAX_ITEMS or findItemIndex(item->getId()) != -1)
      return false;
    items[itemcount++] = move(item);
    return true;
  }
  // ~Library() {
  //   for (int i = 0; i < itemcount; i++) {
  //     delete items[i];
  //   }
  // }
  bool addMember(unique_ptr<Member> m) {
    if (membercount >= MAX_MEMBERS or findMemberIndex(m->getId()) != -1)
      return false;
    members[membercount++] = move(m);
    return true;
  }
  BorrowResult borrow(int memberId, int itemId) {
    int m = findMemberIndex(memberId);
    if (m < 0)
      return BorrowResult::MemberNotFound;
    int i = findItemIndex(itemId);
    if (i < 0)
      return BorrowResult::ItemNotFound;
    if (!items[i]->isavailable())
      return BorrowResult::ItemNotAvailable;
    if (!members[m]->canBorrow())
      return BorrowResult::LimitReached;

    if (loancount >= MAX_LOANS)
      return BorrowResult::LoansFull;

    loans[loancount++] =
        Loan(itemId, memberId, today, today + items[i]->loanPeriodDays());
    items[i]->setavailable(false);
    members[m]->addLoan();
    return BorrowResult::Ok;
  }
  double returnItem(int itemId) {
    for (int l = 0; l < loancount; l++) {
      if (loans[l].getItemId() == itemId and !loans[l].isReturned()) {
        int i = findItemIndex(itemId);
        int m = findMemberIndex(loans[l].getMemberId());
        loans[l].markReturned(today);
        double fee = loans[l].calculateFee(today, items[i]->lateFeePerDay());
        items[i]->setavailable(true);
        members[m]->removeLoan();
        return fee;
      }
    }
    return -1;
  }

  void advanceDays(int n) { today += n; }
  int getToday() const { return today; }
  void printAll() const {
    for (int i = 0; i < itemcount; i++) {
      printItem(i);
    }
  }
  void printMembers() const {
    if (membercount == 0) {
      cout << "No members" << endl;
      return;
    }
    for (int i = 0; i < membercount; i++) {
      cout << members[i]->getId() << " | " << members[i]->getName() << " ("
           << members[i]->getType() << ") loans: " << members[i]->getLoanCount()
           << "/" << members[i]->getMaxLoans() << endl;
    }
  }
  void search(const string &ask) const {
    bool found = false;
    for (int i = 0; i < itemcount; i++) {
      const string &itemsName = items[i]->getTitle();
      if (itemsName.find(ask) != string::npos) {
        found = true;
        printItem(i);
      }
    }
    if (!found) {
      cout << "Not Found" << endl;
    }
  }
  int getItemCount() const { return itemcount; }
  const Item &getItem(int i) const { return *items[i]; }
  void printOverdue() const {
    bool found = false;
    for (int l = 0; l < loancount; l++) {
      if (loans[l].isOverdue(today)) {
        found = true;
        int i = findItemIndex(loans[l].getItemId());
        int m = findMemberIndex(loans[l].getMemberId());
        cout << items[i]->getTitle() << " Member: " << members[m]->getName()
             << " " << "is over due ,due day " << loans[l].getDueDay() << endl;
        cout << "Fee so far: "
             << loans[l].calculateFee(today, items[i]->lateFeePerDay()) << endl;
      }
    }
    if (!found) {
      cout << "No overdue loans" << endl;
    }
  }

private:
  void printItem(int i) const {
    cout << items[i]->describe()
         << (items[i]->isavailable() ? " [available] " : " [borrowed] ")
         << endl;
  }
  int findItemIndex(int id) const {
    for (int i = 0; i < itemcount; i++) {
      if (items[i]->getId() == id)
        return i;
    }
    return -1;
  }
  int findMemberIndex(int id) const {
    for (int i = 0; i < membercount; i++) {
      if (members[i]->getId() == id)
        return i;
    }
    return -1;
  }

  static const int MAX_ITEMS = 100, MAX_MEMBERS = 50, MAX_LOANS = 500;
  unique_ptr<Item> items[MAX_ITEMS];
  unique_ptr<Member> members[MAX_MEMBERS];
  Loan loans[MAX_LOANS];
  int itemcount = 0, membercount = 0, loancount = 0;
  int today = 0;
};