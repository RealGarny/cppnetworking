module;
#include <format>
#include <shared_mutex>
#include <string>
#include <vector>
export module studentRepository;

import student;

export class StudentRepository {
public:
  StudentRepository() {
    students_ = {
        {nextId_++, "Ivanov Ivan Ivanovich", "CS-101", 2500.0, {5, 4, 5, 5}},
        {nextId_++, "Petrov Petr Petrovich", "CS-101", 0.0, {3, 3, 4, 3}},
        {nextId_++, "Sidorova Anna Sergeevna", "CS-102", 3200.0, {5, 5, 5, 5}},
        {nextId_++,
         "Kuznetsov Dmitry Olegovich",
         "CS-102",
         1800.0,
         {4, 4, 4, 5}},
        {nextId_++,
         "Smirnova Elena Viktorovna",
         "CS-103",
         2500.0,
         {5, 4, 4, 4}},
        {nextId_++, "Volkov Alexey Igorevich", "CS-103", 0.0, {3, 4, 3, 4}}};
  }

  std::string getAll() const {
    std::shared_lock lock(mtx_);
    if (students_.empty())
      return "List is empty.\n";

    std::string out;
    for (const auto &s : students_) {
      out += s.format() + '\n';
    }
    return out;
  }

  std::string filterByAverageGreater(double threshold) const {
    std::shared_lock lock(mtx_);
    std::string out;
    for (const auto &s : students_) {
      if (s.averageGrade() > threshold) {
        out += s.format() + '\n';
      }
    }
    return out.empty() ? "No students with average grade > " +
                             std::format("{:.2f}\n", threshold)
                       : out;
  }

  int add(std::string fullName, std::string group, double scholarship,
          std::vector<int> grades) {
    int id = nextId_.fetch_add(1, std::memory_order_relaxed);
    Student newStudent{id, std::move(fullName), std::move(group), scholarship,
                       std::move(grades)};

    std::unique_lock lock(mtx_);
    students_.push_back(std::move(newStudent));
    return id;
  }

  bool update(int id, std::string fullName, std::string group,
              double scholarship, std::vector<int> grades) {
    Student updated{id, std::move(fullName), std::move(group), scholarship,
                    std::move(grades)};

    std::unique_lock lock(mtx_);
    for (auto &student : students_) {
      if (student.id == id) {
        student = std::move(updated);
        return true;
      }
    }
    return false;
  }

  bool remove(int id) {
    std::unique_lock lock(mtx_);
    return std::erase_if(students_,
                         [id](const Student &s) { return s.id == id; }) > 0;
  }

private:
  mutable std::shared_mutex mtx_;
  std::vector<Student> students_;
  std::atomic<int> nextId_{1};
};
