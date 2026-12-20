#pragma once
class Loan {
public:
  Loan() : itemId(0), memberId(0), borrowDay(0), dueDay(0) {}
  Loan(int itemId, int memberId, int borrowDay, int dueDay)
      : itemId(itemId), memberId(memberId), borrowDay(borrowDay),
        dueDay(dueDay) {}

  int getItemId() const { return itemId; }
  int getMemberId() const { return memberId; }
  int getDueDay() const { return dueDay; }
  bool isReturned() const { return returned; }

  void markReturned(int day) {
    returned = true;
    returnDay = day;
  }
  bool isOverdue(int today) const { return !returned && today > dueDay; }

  double calculateFee(int today, double feePerDay) const {
    int endDay = returned ? returnDay : today;
    int lateDays = endDay - dueDay;
    return lateDays > 0 ? lateDays * feePerDay : 0.0;
  }

private:
  int itemId, memberId, borrowDay, dueDay;
  bool returned = false;
  int returnDay = 0;
};