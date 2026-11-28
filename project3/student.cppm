module;
#include <format>
#include <numeric>
#include <string>
#include <vector>
export module student;

export struct Student {
  int id = 0;
  std::string fullName;
  std::string group;
  double scholarship = 0.0;
  std::vector<int> grades;

  double averageGrade() const noexcept {
    if (grades.empty())
      return 0.0;
    double sum = std::accumulate(grades.begin(), grades.end(), 0.0);
    return sum / static_cast<double>(grades.size());
  }

  std::string format() const {
    std::string gradesStr;
    for (size_t i = 0; i < grades.size(); ++i) {
      if (i > 0)
        gradesStr += ',';
      gradesStr += std::to_string(grades[i]);
    }
    return std::format(
        "[ID: {}] {} | Gr: {} | Stipend: {:.2f} | Grades: [{}] | Avg: {:.2f}",
        id, fullName, group, scholarship, gradesStr, averageGrade());
  }
};