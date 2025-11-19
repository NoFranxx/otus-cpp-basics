#include <algorithm>
#include <atomic>
#include <cctype>
#include <chrono>
#include <condition_variable>
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <mutex>
#include <queue>
#include <string>
#include <thread>
#include <unordered_map>
#include <vector>

const size_t TOPK = 10;

using Counter = std::unordered_map<std::string, std::size_t>;

void count_words(const std::string& text, Counter& counter);

void merge_counters(Counter& dest, Counter&& src);

void print_topk(std::ostream& stream, const Counter&, const size_t k);

int main(int argc, char* argv[]) {
	if (argc < 2) {
		std::cerr << "Usage: topk_words [FILES...]\n";
		return EXIT_FAILURE;
	}

	auto start = std::chrono::high_resolution_clock::now();

	unsigned int num_threads = std::thread::hardware_concurrency();
	if (num_threads == 0) {
		std::cout << "error determining the number of threads, we use 2 threads" << std::endl;
		num_threads = 2;
	}

	std::queue<std::string> tasks;
	std::mutex queue_mutex;
	std::condition_variable cv;
	std::atomic<bool> done{false};

	std::thread reader([&]() {
		constexpr size_t CHUNK_SIZE = 1 << 20;
		std::vector<char> buf(CHUNK_SIZE);

		for (int i = 1; i < argc; ++i) {
			std::ifstream file(argv[i], std::ios::binary);
			if (!file.is_open()) {
				std::cerr << "Failed to open file: " << argv[i] << '\n';
				continue;
			}

			std::string remainder;
			while (file.read(buf.data(), buf.size()) || file.gcount() > 0) {
				std::streamsize bytes_read = file.gcount();
				std::string chunk = remainder;
				chunk.append(buf.data(), bytes_read);
				
				// Найти последний пробельный символ для корректного разбиения слов
				size_t last_space = chunk.find_last_of(" \t\n\r");
				
				if (last_space != std::string::npos && !file.eof()) {
					// Отправляем часть до последнего пробела
					remainder = chunk.substr(last_space + 1);
					chunk.resize(last_space + 1);
				} else {
					// Это последний чанк файла или не нашли пробел - отправляем всё
					remainder.clear();
				}
				
				if (!chunk.empty()) {
					std::lock_guard<std::mutex> lock(queue_mutex);
					tasks.push(std::move(chunk));
					cv.notify_one();
				}
			}
			
			// Отправляем остаток, если есть
			if (!remainder.empty()) {
				std::lock_guard<std::mutex> lock(queue_mutex);
				tasks.push(std::move(remainder));
				cv.notify_one();
			}
		}
		done = true;
		cv.notify_all();
		});

	std::vector<std::thread> workers;
	std::vector<Counter> local_maps(num_threads);

	auto worker_func = [&](int tid) {
		Counter local;
		local.reserve(65536);

		while (true) {
			std::string task;
			{
				std::unique_lock<std::mutex> lock(queue_mutex);
				cv.wait(lock, [&] { return !tasks.empty() || done; });
				if (tasks.empty()) {
					if (done) break;
					else continue;
				}
				task = std::move(tasks.front());
				tasks.pop();
			}
			count_words(task, local);
		}
		local_maps[tid] = std::move(local);
		};

	for (unsigned int i = 0; i < num_threads; ++i)
		workers.emplace_back(worker_func, i);

	reader.join();
	for (auto& w : workers)
		w.join();

	Counter global;
	global.reserve(131072);
	for (auto& local : local_maps)
		merge_counters(global, std::move(local));

	print_topk(std::cout, global, TOPK);

	auto end = std::chrono::high_resolution_clock::now();
	auto elapsed_us = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();
	std::cout << "Elapsed time is " << elapsed_us << " us\n";
}

inline void tolower_inplace(std::string& s) noexcept {
	for (auto& ch : s)
		ch = static_cast<unsigned char>(std::tolower(ch));
}

void count_words(const std::string& text, Counter& counter) {
	std::string word;
	word.reserve(64);
	
	for (char ch : text) {
		if (std::isspace(static_cast<unsigned char>(ch))) {
			if (!word.empty()) {
				tolower_inplace(word);
				++counter[word];
				word.clear();
			}
		} else {
			word += ch;
		}
	}
	
	// Обработка последнего слова, если строка не заканчивается пробелом
	if (!word.empty()) {
		tolower_inplace(word);
		++counter[word];
	}
}

void merge_counters(Counter& dest, Counter&& src) {
	for (auto& pair : src)
	dest[pair.first] += pair.second;
}

void print_topk(std::ostream& stream, const Counter& counter, const size_t k) {
	if (counter.empty()) return;

	std::vector<Counter::const_iterator> words;
	words.reserve(counter.size());
	for (auto it = counter.begin(); it != counter.end(); ++it)
		words.push_back(it);

	std::partial_sort(
		words.begin(),
		std::next(words.begin(), std::min(k, words.size())),
		words.end(),
		[](const auto& lhs, const auto& rhs) {
			return lhs->second > rhs->second;
		});

	for (size_t i = 0; i < std::min(k, words.size()); ++i)
		stream << std::setw(6) << words[i]->second << " " << words[i]->first << '\n';
}