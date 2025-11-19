#include <algorithm>
#include <fstream>
#include <iostream>
#include <map>
#include <mutex>
#include <sstream>
#include <string>
#include <thread>
#include <vector>

std::mutex merge_mutex;

std::map<std::string, int> count_words(const std::string &text) {
  std::map<std::string, int> counts;
  std::istringstream stream(text);
  std::string word;

  while (stream >> word) {
    word.erase(std::remove_if(word.begin(), word.end(), ::ispunct), word.end());

    std::transform(word.begin(), word.end(), word.begin(), ::tolower);
    if (!word.empty()) {
      counts[word]++;
    }
  }

  return counts;
}

void merge_counts(const std::map<std::string, int> &local,
                  std::map<std::string, int> &global) {
  merge_mutex.lock();
  for (const auto [word, count] : local) {
    global[word] += count;
  }
  merge_mutex.unlock();
}

void process_chunk(const std::string &chunk,
                   std::map<std::string, int> &global) {
  auto local_counts = count_words(chunk);
  merge_counts(local_counts, global);
}

int main() {
  const std::string filename = "input.txt";
  const int num_threads = 4;

  std::ifstream file(filename);

  std::string content(
      (std::istreambuf_iterator<char>(file)),
      std::istreambuf_iterator<char>()); //(begin iterator, end iterator)
  file.close();

  size_t chunk_size = content.size() / num_threads;
  std::vector<std::string> chunks;

  for (int i = 0; i < num_threads; ++i) {
    size_t start = i * chunk_size;
    size_t end = (i == num_threads - 1) ? content.size() : (i + 1) * chunk_size;

    // avoid splitting words
    if (end < content.size()) {
      while (end < content.size() && !isspace(content[end])) {
        ++end;
      }
    }

    chunks.push_back(content.substr(start, end - start));
  }

  std::map<std::string, int> global_counts;
  std::vector<std::thread> threads;

  for (const auto &chunk : chunks) {
    threads.emplace_back(process_chunk, chunk, std::ref(global_counts));
  }

  for (auto &t : threads) {
    t.join();
  }

  std::cout << "Word Count Results:\n";
  std::cout << "-------------------\n";

  std::vector<std::pair<std::string, int>> pair_vector(global_counts.begin(),
                                                       global_counts.end());
  std::sort(
      pair_vector.begin(), pair_vector.end(),
      [](const std::pair<std::string, int> &a,
         const std::pair<std::string, int> &b) { return a.second > b.second; });

  for (const auto pair : pair_vector) {
    std::cout << pair.first << ": " << pair.second << std::endl;
  }

  std::cout << "\nTotal unique words: " << global_counts.size() << std::endl;

  return 0;
}
