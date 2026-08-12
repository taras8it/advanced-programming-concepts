#include "file_watcher.h"

FileWatcher::FileWatcher(std::vector<std::string> paths, std::chrono::duration<int, std::milli> delay) :
        paths_to_watch_{std::move(paths)},
        delay_{delay} {
    // Write the time of the last change for all files
    for (const auto &file: paths_to_watch_) {
        paths_[file] = std::__fs::filesystem::last_write_time(file);
    }
}

void FileWatcher::start(const std::function<void(std::string, FileStatus)> &action) {
    // While there are files to watch
    while (!paths_to_watch_.empty()) {
        // Wait for "delay" milliseconds
        std::this_thread::sleep_for(delay_);

        // Check if the file was erased
        auto it = paths_.begin();
        while (it != paths_.end()) {
            if (!std::filesystem::exists(it->first)) {
                action(it->first, FileStatus::erased);
                paths_to_watch_.erase(std::remove(paths_to_watch_.begin(), paths_to_watch_.end(), it->first),
                                      paths_to_watch_.end());
                it = paths_.erase(it);
            } else {
                it++;
            }
        }

        // Check if the file was changed
        for (const auto &file: paths_to_watch_) {

            // Update the last edit time
            auto time = std::__fs::filesystem::last_write_time(file);
            if (paths_[file] != time) {
                paths_[file] = time;

                // Call the action function
                action(file, FileStatus::modified);
            }
        }
    }
}
