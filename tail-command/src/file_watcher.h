#ifndef TAIL_COMMAND_FILE_WATCHER_H
#define TAIL_COMMAND_FILE_WATCHER_H

#include <filesystem>
#include <chrono>
#include <thread>
#include <functional>
#include <utility>
#include <unordered_map>
#include <algorithm>
#include <vector>

/**
 * A class to watch changes of the files
 */
class FileWatcher {
public:
    /**
     * Supported statuses of files: modified and erased
     */
    enum class FileStatus {
        modified, erased
    };

    /**
     * Create a FileWatcher instance with a vector of file names to watch
     * Specify a time how often to check for changes
     *
     * @param paths - paths to files to watch
     * @param delay - time to wait between checks
     */
    FileWatcher(std::vector<std::string> paths, std::chrono::duration<int, std::milli> delay);

    /**
     * Start watching for changes
     *
     * When a file is modified or erased, the action function is called with
     * the specific status.
     * @param action - the function to call when the file is updated. The
     * function takes two parameters - file name and status
     */
    void start(const std::function<void(std::string, FileStatus)> &action);

private:
    // A delay to wait
    std::chrono::duration<int, std::milli> delay_;

    // File path to watch
    std::vector<std::string> paths_to_watch_;

    // A map of file path and the time of the last change
    std::unordered_map<std::string, std::filesystem::file_time_type> paths_;
};

#endif //TAIL_COMMAND_FILE_WATCHER_H
