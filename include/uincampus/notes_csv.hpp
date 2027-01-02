#ifndef UINCAMPUS_NOTES_CSV_HPP
#define UINCAMPUS_NOTES_CSV_HPP

#include <filesystem>
#include <string>
#include <vector>

namespace uin {

struct NoteCsv {
  std::string matricule;
  std::string nom;
  std::string codeUE;
  double note;
};

struct ResultatLecture {
  std::vector<NoteCsv> notes;
  std::vector<std::string> erreurs;
};

void ecrireCsv(const std::filesystem::path &chemin,
               const std::vector<NoteCsv> &notes);

ResultatLecture lireCsv(const std::filesystem::path &chemin);

} // namespace uin

#endif
