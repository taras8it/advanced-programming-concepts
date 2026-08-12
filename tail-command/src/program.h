#ifndef TAIL_COMMAND_PROGRAM_H
#define TAIL_COMMAND_PROGRAM_H

#include <iostream>
#include <vector>
#include <charconv>
#include <sstream>
#include <fstream>

/**
 * A class for the program
 */
class program {
public:
    /**
     * The entry point to run the program
     *
     * @param argc - the number of arguments
     * @param argv - the array of arguments
     */
    static void start(int argc, char **argv);

private:
    // A string describing the usage of the command
    inline static const std::string usage = "usage: tail_command [-f] [-q | -v] [-c # | -n #] [file ...]\n";

    // A structure to store parameters
    struct Parameters {
        bool num = false; // -n flag found
        int num_count = 10; // number of lines
        bool bytes = false; // -c flag
        int bytes_count{};  // number of bytes
        bool quiet = false; // -q flag
        bool file_name = false; // -v flag
        bool watch = false; // -f flag
        std::vector<std::string> files{}; // file names
    };

    /**
     * A function to parse parameters to the structure
     *
     * End the program if parameters were misused
     * @param argc - the number of arguments
     * @param argv - the array of arguments
     * @return Parameters structure
     */
    static Parameters parse_parameters(int argc, char **argv);

    /**
     * Check if file exists
     *
     * End the program if the file was not found
     * @param file - a file stream
     * @param file_name - a file name
     */
    static void check_file_to_exist(const std::ifstream &file, const std::string &file_name);

    /**
     * Get a pretty file header to print:
     *      ==> <file_name> <==
     *
     * @param file_name - a file name
     * @return a string of the header
     */
    static std::string get_file_header(const std::string &file_name);

    /**
     * Read num last lines from the file
     *
     * @param file_name - a file name
     * @param num - a number of lines to read
     * @return a string of the file's content
     */
    static std::string read_file_lines(const std::string &file_name, int num);

    /**
     * Read num last bytes from the file
     *
     * @param file_name - a file name
     * @param num - a number of bytes to read
     * @return a string of the file's content
     */
    static std::string read_file_bytes(const std::string &file_name, int num);

    /**
     * A wrapper over read_file_lines and read_file_bytes
     *
     * The function determines which function to use from the parameters
     * @param file_name - a file name
     * @param parameters - parameters object
     * @return a string of the file's content
     */
    static std::string read_file(const std::string &file_name, const Parameters &parameters);

    /**
     * Get a content of the full file
     *
     * @param file_name - a file name
     * @return a string of the file's content
     */
    static std::string get_file_content(const std::string &file_name);

    /**
     * A function to process parameters and control the further go of the program
     * @param parameters - parameters object
     */
    static void process(const Parameters &parameters);

    /**
     * Exit the program with "invalid option" message
     * @param option - an option to print
     */
    static void exit_on_invalid_option(const std::string &option);

    /**
     * Exit the program with "illegal offset" message
     * @param option - a string to print
    */
    static void exit_on_illegal_offset(const std::string &string);

    /**
     * Exit the program with message about usage of the program
     */
    static void exit_with_usage();

    /**
     * A function to read data from std::cin
     *
     * It is used in pipes when there are no files in parameters
     * @param parameters - parameters object
     * @return
     */
    static std::string read_cin(const program::Parameters &parameters);
};

#endif //TAIL_COMMAND_PROGRAM_H
