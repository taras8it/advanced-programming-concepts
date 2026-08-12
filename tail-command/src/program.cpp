#include "program.h"
#include "file_watcher.h"

void program::start(int argc, char **argv) {
    auto parameters = parse_parameters(argc, argv);
    process(parameters);
}

program::Parameters program::parse_parameters(int argc, char **argv) {
    auto parameters = Parameters();

    // A flag to start parsing parameters when the file was found
    bool file_found = false;

    // Iterate over all arguments
    for (int i = 1; i < argc; i++) {
        auto arg = std::string(argv[i]);

        if (arg[0] == '-' && !file_found) {
            if (arg == "-v") {
                if (parameters.quiet)
                    exit_with_usage();

                parameters.file_name = true;
            } else if (arg == "-q") {
                if (parameters.file_name)
                    exit_with_usage();

                parameters.quiet = true;
            } else if (arg == "-f") {
                parameters.watch = true;
            } else if (arg == "-n") {
                if (parameters.bytes)
                    exit_with_usage();

                // Cast value to int
                char *p;
                int value = (int) strtol(argv[++i], &p, 10);

                if (*p)
                    exit_on_illegal_offset(argv[i]);

                if (value < 0)
                    exit_on_illegal_offset(argv[i]);

                parameters.num = true;
                parameters.num_count = value;
            } else if (arg == "-c") {
                if (parameters.num)
                    exit_with_usage();

                // Cast value to int
                char *p;
                int value = (int) strtol(argv[++i], &p, 10);

                if (*p)
                    exit_on_illegal_offset(argv[i]);

                if (value < 0)
                    exit_on_illegal_offset(argv[i]);

                parameters.bytes = true;
                parameters.bytes_count = value;
            } else {
                exit_on_invalid_option(arg);
            }
        } else {
            file_found = true;
            parameters.files.push_back(arg);
        }
    }

    return parameters;
}

void program::check_file_to_exist(const std::ifstream &file, const std::string &file_name) {
    if (file.fail()) {
        std::cout << file_name << ": No Such file or directory\n";
        exit(0);
    }
}

std::string program::get_file_header(const std::string &file_name) {
    std::stringstream ss;
    ss << "==> " << file_name << " <==\n";
    return ss.str();
}

std::string program::read_file_lines(const std::string &file_name, int num) {
    std::stringstream ss;

    std::ifstream file(file_name);
    check_file_to_exist(file, file_name);

    std::string line;
    std::vector<std::string> lines;

    while (std::getline(file, line)) {
        lines.push_back(line);
    }

    file.close();

    size_t starting_line = ((int) lines.size() - num) < 0 ? 0 : lines.size() - num;
    for (size_t i = starting_line; i < lines.size(); i++) {
        ss << lines[i] << "\n";
    }

    return ss.str();
}

std::string program::read_file_bytes(const std::string &file_name, int num) {
    std::stringstream ss;

    std::ifstream file(file_name);
    check_file_to_exist(file, file_name);

    file.seekg(-num, std::ios_base::end);

    ss << file.rdbuf();
    file.close();

    return ss.str();
}

std::string program::read_file(const std::string &file_name, const program::Parameters &parameters) {
    if (parameters.bytes)
        return read_file_bytes(file_name, parameters.bytes_count);
    else
        return read_file_lines(file_name, parameters.num_count);
}

std::string program::get_file_content(const std::string &file_name) {
    std::stringstream ss;
    std::ifstream file(file_name);
    check_file_to_exist(file, file_name);

    ss << file.rdbuf();

    file.close();

    return ss.str();
}

void program::process(const program::Parameters &parameters) {
    if (parameters.files.empty()) {
        // If there are no files, then read from std::cin
        std::cout << read_cin(parameters);
    } else if (parameters.files.size() == 1) {
        if (parameters.file_name) {
            std::cout << get_file_header(parameters.files[0]);
        }

        std::cout << read_file(parameters.files[0], parameters);
    } else {
        for (int i = 0; i < parameters.files.size(); i++) {
            const auto file = parameters.files[i];
            if (!parameters.quiet) {
                std::cout << get_file_header(file);
            }

            std::cout << read_file(parameters.files[i], parameters);
            std::cout << ((i == (parameters.files.size() - 1)) ? "\n" : "\n\n");
        }
    }

    if (parameters.watch) {
        // Watch files
        FileWatcher fw{parameters.files, std::chrono::milliseconds(500)};

        // Start monitoring the file for changes and (in case of changes)
        // run a user provided lambda function
        fw.start([&parameters](const std::string &file, FileWatcher::FileStatus status) -> void {
            switch (status) {
                case FileWatcher::FileStatus::modified:
                    std::cout << "\n\n";
                    if (!(parameters.quiet || parameters.files.size() <= 1)) {
                        std::cout << get_file_header(file);
                    }
                    std::cout << get_file_content(file);
                    break;
                case FileWatcher::FileStatus::erased:
                    std::cout << "File erased: " << file << '\n';
                    break;
                default:
                    throw std::invalid_argument("Error! Unknown file status.\n");
            }
        });
    }
}

void program::exit_on_invalid_option(const std::string &option) {
    std::cout << "tail_command: invalid option - -" << option << "\n" << usage;
    exit(0);
}

void program::exit_on_illegal_offset(const std::string &string) {
    std::cout << "tail_command: illegal offset - " << string << "\n";
    exit(0);
}

void program::exit_with_usage() {
    std::cout << usage;
    exit(0);
}

std::string program::read_cin(const program::Parameters &parameters) {
    if (parameters.bytes) {
        // Read std::cin to the string
        std::stringstream ss;
        ss << std::cin.rdbuf();
        std::string input = ss.str();

        int n = parameters.bytes_count;

        if (n > input.size()) {
            return input;
        }
        return input.substr(input.size() - n);
    } else {
        int num = parameters.num_count;

        // Read std::cin to a vector of strings
        std::stringstream ss;
        std::string line;
        std::vector<std::string> lines;
        while (std::getline(std::cin, line)) {
            lines.push_back(line);
        }

        size_t starting_line = ((int) lines.size() - num) < 0 ? 0 : lines.size() - num;
        for (size_t i = starting_line; i < lines.size(); i++) {
            ss << lines[i] << "\n";
        }

        return ss.str();
    }
}
