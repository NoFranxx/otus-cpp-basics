#include <algorithm>
#include <iostream>
#include <limits>
#include <vector>
#include <thread>
#include <mutex>
#include <atomic>

#include "CRC32.hpp"
#include "IO.hpp"

/// @brief Переписывает последние 4 байта значением value
void replaceLastFourBytes(std::vector<char> &data, uint32_t value) {
  std::copy_n(reinterpret_cast<const char *>(&value), 4, data.end() - 4);
}

/**
 * @brief Формирует новый вектор с тем же CRC32, добавляя в конец оригинального
 * строку injection и дополнительные 4 байта
 * @details При формировании нового вектора последние 4 байта не несут полезной
 * нагрузки и подбираются таким образом, чтобы CRC32 нового и оригинального
 * вектора совпадали
 * @param original оригинальный вектор
 * @param injection произвольная строка, которая будет добавлена после данных
 * оригинального вектора
 * @return новый вектор
 */
/** 
std::vector<char> hack(const std::vector<char> &original,
                       const std::string &injection) {
  const uint32_t originalCrc32 = crc32(original.data(), original.size());

  std::vector<char> result(original.size() + injection.size() + 4);
  auto it = std::copy(original.begin(), original.end(), result.begin());
  std::copy(injection.begin(), injection.end(), it);


   // Внимание: код ниже крайне не оптимален.
   // В качестве доп. задания устраните избыточные вычисления

  const size_t maxVal = std::numeric_limits<uint32_t>::max();
  for (size_t i = 0; i < maxVal; ++i) {
    // Заменяем последние четыре байта на значение i
    replaceLastFourBytes(result, uint32_t(i));
    // Вычисляем CRC32 текущего вектора result
    auto currentCrc32 = crc32(result.data(), result.size());

    if (currentCrc32 == originalCrc32) {
      std::cout << "Success\n";
      return result;
    }
    // Отображаем прогресс
    if (i % 1000 == 0) {
      std::cout << "progress: "
                << static_cast<double>(i) / static_cast<double>(maxVal)
                << std::endl;
    }
  }
  throw std::logic_error("Can't hack");
}
*/

std::vector<char> hack_multithreaded(const std::vector<char>& original, const std::string& injection, int num_threads = std::thread::hardware_concurrency()) {
    const uint32_t originalCrc32 = crc32(original.data(), original.size());
    std::vector<char> result(original.size() + injection.size() + 4);
    auto it = std::copy(original.begin(), original.end(), result.begin());
    std::copy(injection.begin(), injection.end(), it);

    const size_t maxVal = std::numeric_limits<uint32_t>::max();
    size_t range = maxVal / num_threads + 1;

    std::atomic<bool> found{false};
    std::vector<char> answer;
    std::mutex answer_mutex;
    std::vector<std::thread> threads;

    for (int t = 0; t < num_threads; ++t) {
        size_t begin = t * range;
        size_t end = std::min<size_t>((t + 1) * range, maxVal);
        threads.emplace_back([&, begin, end, t]() {
            std::vector<char> local_result = result;
            double last_progress = -1.0;
            for (size_t i = begin; i < end && !found.load(); ++i) {
                replaceLastFourBytes(local_result, static_cast<uint32_t>(i));
                auto currentCrc32 = crc32(local_result.data(), local_result.size());
                if (currentCrc32 == originalCrc32) {
                    std::lock_guard<std::mutex> lock(answer_mutex);
                    if (!found.exchange(true)) {
                        answer = local_result;
                        std::cout << "\nSuccess (thread " << t << ") i=" << i << std::endl;
                    }
                    return;
                }
                // Обновлять прогресс каждые ~0.1%
                if ((i - begin) % 50000 == 0 || i == end - 1) {
                    double progress = 100.0 * double(i - begin) / double(end - begin);
                    if (progress - last_progress >= 0.01 || i == end - 1) {
                        printf("\r[Flow %d] Progress: %6.2f%%", t, progress);
                        fflush(stdout);
                        last_progress = progress;
                    }
                }
            }
            if (!found && t == 0) std::cout << std::endl; // переход на новую строку в конце, для потока 0
        });
    }
    for (auto& th : threads) th.join();
    if (answer.empty()) throw std::logic_error("Can't hack");
    printf("\n"); // коррекция после прогресс-бара
    return answer;
}

int main(int argc, char **argv) {
  if (argc != 3) {
    std::cerr << "Call with two args: " << argv[0]
              << " <input file> <output file>\n";
    return 1;
  }

  try {
    const std::vector<char> data = readFromFile(argv[1]);
    const std::vector<char> badData = hack_multithreaded(data, "He-he-he");
    writeToFile(argv[2], badData);
  } catch (std::exception &ex) {
    std::cerr << ex.what() << '\n';
    return 2;
  }
  return 0;
}
