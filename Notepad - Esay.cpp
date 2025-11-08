#include <iostream>



#include <fstream>



#include <string>



#include <vector>



#ifdef _WIN32

#include <windows.h>

#endif



// Global variable to track language (0 = English, 1 = Chinese)

int language = 0; // Default to English



// Function prototypes



void setConsoleEncoding();



void displayHelp();



void displayHelpChinese();



void openFile(const std::string& filename);



void openFileAndEditLine(const std::string& filename, int lineNumber, const std::string& type, const std::string& content, int position);







void saveFile(const std::string& filename, const std::vector<std::string>& lines);



void createFile(const std::string& filename, const std::string& content);



std::vector<std::string> readLinesFromConsole();



// New helper functions for refactored code

std::vector<std::string> readFileLines(const std::string& filename);



bool editLine(std::vector<std::string>& lines, int lineNumber, const std::string& type, const std::string& content, int position);



// Command handlers

void handleEditCommand(int argc, char* argv[], const std::string& filename);

void handleViewCommand(int argc, char* argv[]);

void handleSaveCommand(int argc, char* argv[]);

void handleCreateCommand(int argc, char* argv[]);

void handleUntitledCommand(int argc, char* argv[]);

void handleLanguageCommand(int argc, char* argv[]);







void saveFile(const std::string& filename, const std::vector<std::string>& lines);



void createFile(const std::string& filename, const std::string& content);



std::vector<std::string> readLinesFromConsole();

int main(int argc, char* argv[])

{

    // Set console encoding for better character support

    setConsoleEncoding();

    

    // Check command line arguments

    if (argc < 2) {

        displayHelp();

        return 0;

    }

    std::string command = argv[1];
    
    if (command == "help" || command == "-h" || command == "--help") {
        displayHelp();
        return 0;
    }
    
    if (command == "edit") {
        if (argc < 3) {
            std::cout << "Please specify a filename.\n";
            displayHelp();
            return 1;
        }
        
        std::string filename = argv[2];
        handleEditCommand(argc, argv, filename);
        return 0;
    }
    
    if (command == "view") {
        handleViewCommand(argc, argv);
        return 0;
    }
    
    if (command == "save") {
        handleSaveCommand(argc, argv);
        return 0;
    }
    
    if (command == "create") {
        handleCreateCommand(argc, argv);
        return 0;
    }
    
    if (command == "untitled") {
        handleUntitledCommand(argc, argv);
        return 0;
    }
    
    if (command == "language") {
        handleLanguageCommand(argc, argv);
        return 0;
    }
    
    std::cout << "Unknown command: " << command << "\n";
    displayHelp();
    return 1;
}

void displayHelp() {
    if (language == 1) {
        displayHelpChinese();
        return;
    }
    
    std::cout << "Notepad - Esay (CLI Version)" << std::endl;
    std::cout << "Usage: Notepad-Esay.exe [command] [filename] [line_number] [type] [content]" << std::endl << std::endl;
    std::cout << "Commands:" << std::endl;
    std::cout << "  view <filename>                           Display the contents of a file" << std::endl;
    std::cout << "  edit <filename>                           Open and display a file" << std::endl;
    std::cout << "  edit <filename> <line> <type> <content>   Edit a specific line in a file" << std::endl;
    std::cout << "     Types:" << std::endl;
    std::cout << "       add:    Add content to the end of the specified line" << std::endl;
    std::cout << "       edit:   Replace the entire content of the specified line" << std::endl;
    std::cout << "       ledit:  Insert content at a specific position in the line" << std::endl;
    std::cout << "         Usage: edit <filename> <line> ledit <position> <content>" << std::endl;
    std::cout << "  create <filename> [content]               Create a new file with optional initial content" << std::endl;
    std::cout << "  untitled                                  Create a new untitled file in memory" << std::endl;
    std::cout << "  save <filename>                           Save text from stdin to a file" << std::endl;
    std::cout << "  language <ch/en>                          Switch language between Chinese and English" << std::endl;
    std::cout << "  help, -h, --help                          Display this help message" << std::endl << std::endl;
    std::cout << "Examples:" << std::endl;
    std::cout << "  Notepad-Esay.exe view myfile.txt" << std::endl;
    std::cout << "  Notepad-Esay.exe edit myfile.txt" << std::endl;
    std::cout << "  Notepad-Esay.exe edit myfile.txt 3 edit \"New content for line 3\"" << std::endl;
    std::cout << "  Notepad-Esay.exe edit myfile.txt 5 add \" Additional content\"" << std::endl;
    std::cout << "  Notepad-Esay.exe edit myfile.txt 2 ledit 5 \"inserted\"" << std::endl;
    std::cout << "  Notepad-Esay.exe create myfile.txt" << std::endl;
    std::cout << "  Notepad-Esay.exe create myfile.txt \"Initial content\"" << std::endl;
    std::cout << "  Notepad-Esay.exe untitled" << std::endl;
    std::cout << "  Notepad-Esay.exe language ch" << std::endl;
    std::cout << "  Notepad-Esay.exe save myfile.txt" << std::endl;
}

void openFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cout << "Could not open file: " << filename << "\n";
        return;
    }
    
    std::string line;
    std::cout << "Contents of " << filename << ":\n";
    std::cout << "------------------------\n";
    while (std::getline(file, line)) {
        std::cout << line << "\n";
    }
    std::cout << "------------------------\n";
    file.close();
}

void saveFile(const std::string& filename, const std::vector<std::string>& lines) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cout << "Could not create file: " << filename << "\n";
        return;
    }
    
    for (const auto& line : lines) {
        file << line << "\n";
    }
    
    file.close();
    std::cout << "File saved successfully: " << filename << "\n";
}

std::vector<std::string> readLinesFromConsole() {
    std::vector<std::string> lines;
    std::string line;
    
    std::cout << "Enter text (press Ctrl+Z followed by Enter to finish on Windows):\n";
    while (std::getline(std::cin, line)) {
        lines.push_back(line);
    }
    
    return lines;
}

void setConsoleEncoding() {
#ifdef _WIN32
    // Set console code page to UTF-8 for better Chinese character support
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
}

void displayHelpChinese() {
    std::cout << "\xE8\xAE\xB0\xE4\xBA\x8B\xE6\x9C\xAC - Esay (\xE5\x91\xBD\xE4\xBB\xA4\xE8\xA1\x8C\xE7\x89\x88\xE6\x9C\xAC)" << std::endl;
    std::cout << "\xE7\x94\xA8\xE6\xB3\x95: Notepad-Esay.exe [\xE5\x91\xBD\xE4\xBB\xA4] [\xE6\x96\x87\xE4\xBB\xB6\xE5\x90\x8D] [\xE8\xA1\x8C\xE5\x8F\xB7] [\xE7\xB1\xBB\xE5\x9E\x8B] [\xE5\x86\x85\xE5\xAE\xB9]" << std::endl << std::endl;
    std::cout << "\xE5\x91\xBD\xE4\xBB\xA4:" << std::endl;
    std::cout << "  view <\xE6\x96\x87\xE4\xBB\xB6\xE5\x90\x8D>                             \xE6\x98\xBE\xE7\xA4\xBA\xE6\x96\x87\xE4\xBB\xB6\xE5\x86\x85\xE5\xAE\xB9" << std::endl;
    std::cout << "  edit <\xE6\x96\x87\xE4\xBB\xB6\xE5\x90\x8D>                             \xE6\x89\x93\xE5\xBC\x80\xE5\xB9\xB6\xE6\x98\xBE\xE7\xA4\xBA\xE6\x96\x87\xE4\xBB\xB6" << std::endl;
    std::cout << "  edit <\xE6\x96\x87\xE4\xBB\xB6\xE5\x90\x8D> <\xE8\xA1\x8C\xE5\x8F\xB7> <\xE7\xB1\xBB\xE5\x9E\x8B> <\xE5\x86\x85\xE5\xAE\xB9>        \xE7\xBC\x96\xE8\xBE\x91\xE6\x96\x87\xE4\xBB\xB6\xE4\xB8\xAD\xE7\x9A\x84\xE7\x89\xB9\xE5\xAE\x9A\xE8\xA1\x8C" << std::endl;
    std::cout << "     \xE7\xB1\xBB\xE5\x9E\x8B:" << std::endl;
    std::cout << "       add:    \xE5\x9C\xA8\xE6\x8C\x87\xE5\xAE\x9A\xE8\xA1\x8C\xE6\x9C\xAB\xE5\xB0\xBE\xE6\xB7\xBB\xE5\x8A\xA0\xE5\x86\x85\xE5\xAE\xB9" << std::endl;
    std::cout << "       edit:   \xE6\x9B\xBF\xE6\x8D\xA2\xE6\x8C\x87\xE5\xAE\x9A\xE8\xA1\x8C\xE7\x9A\x84\xE6\x95\xB4\xE4\xB8\xAA\xE5\x86\x85\xE5\xAE\xB9" << std::endl;
    std::cout << "       ledit:  \xE5\x9C\xA8\xE8\xA1\x8C\xE4\xB8\xAD\xE7\x9A\x84\xE7\x89\xB9\xE5\xAE\x9A\xE4\xBD\x8D\xE7\xBD\xAE\xE6\x8F\x92\xE5\x85\xA5\xE5\x86\x85\xE5\xAE\xB9" << std::endl;
    std::cout << "         \xE7\x94\xA8\xE6\xB3\x95: edit <\xE6\x96\x87\xE4\xBB\xB6\xE5\x90\x8D> <\xE8\xA1\x8C\xE5\x8F\xB7> ledit <\xE4\xBD\x8D\xE7\xBD\xAE> <\xE5\x86\x85\xE5\xAE\xB9>" << std::endl;
    std::cout << "  create <\xE6\x96\x87\xE4\xBB\xB6\xE5\x90\x8D> [\xE5\x86\x85\xE5\xAE\xB9]                    \xE5\x88\x9B\xE5\xBB\xBA\xE5\xB8\xA6\xE6\x9C\x89\xE5\x8F\xAF\xE9\x80\x89\xE5\x88\x9D\xE5\xA7\x8B\xE5\x86\x85\xE5\xAE\xB9\xE7\x9A\x84\xE6\x96\xB0\xE6\x96\x87\xE4\xBB\xB6" << std::endl;
    std::cout << "  untitled                                  \xE5\x9C\xA8\xE5\x86\x85\xE5\xAD\x98\xE4\xB8\xAD\xE5\x88\x9B\xE5\xBB\xBA\xE6\x96\xB0\xE7\x9A\x84\xE6\x97\xA0\xE6\xA0\x87\xE9\xA2\x98\xE6\x96\x87\xE4\xBB\xB6" << std::endl;
    std::cout << "  save <\xE6\x96\x87\xE4\xBB\xB6\xE5\x90\x8D>                             \xE5\xB0\x86\xE6\xA0\x87\xE5\x87\x86\xE8\xBE\x93\xE5\x85\xA5\xE7\x9A\x84\xE6\x96\x87\xE6\x9C\xAC\xE4\xBF\x9D\xE5\xAD\x98\xE5\x88\xB0\xE6\x96\x87\xE4\xBB\xB6" << std::endl;
    std::cout << "  language <ch/en>                          \xE5\x9C\xA8\xE4\xB8\xAD\xE6\x96\x87\xE5\x92\x8C\xE8\x8B\xB1\xE6\x96\x87\xE4\xB9\x8B\xE9\x97\xB4\xE5\x88\x87\xE6\x8D\xA2\xE8\xAF\xAD\xE8\xA8\x80" << std::endl;
    std::cout << "  help, -h, --help                          \xE6\x98\xBE\xE7\xA4\xBA\xE6\xAD\xA4\xE5\xB8\xAE\xE5\x8A\xA9\xE4\xBF\xA1\xE6\x81\xAF" << std::endl << std::endl;
    std::cout << "\xE7\xA4\xBA\xE4\xBE\x8B:" << std::endl;
    std::cout << "  Notepad-Esay.exe view myfile.txt" << std::endl;
    std::cout << "  Notepad-Esay.exe edit myfile.txt" << std::endl;
    std::cout << "  Notepad-Esay.exe edit myfile.txt 3 edit \"\xE7\xAC\xAC\x33\xE8\xA1\x8C\xE7\x9A\x84\xE6\x96\xB0\xE5\x86\x85\xE5\xAE\xB9\"" << std::endl;
    std::cout << "  Notepad-Esay.exe edit myfile.txt 5 add \" \xE9\x99\x84\xE5\x8A\xA0\xE5\x86\x85\xE5\xAE\xB9\"" << std::endl;
    std::cout << "  Notepad-Esay.exe edit myfile.txt 2 ledit 5 \"\xE6\x8F\x92\xE5\x85\xA5\xE7\x9A\x84\xE5\x86\x85\xE5\xAE\xB9\"" << std::endl;
    std::cout << "  Notepad-Esay.exe create myfile.txt" << std::endl;
    std::cout << "  Notepad-Esay.exe create myfile.txt \"\xE5\x88\x9D\xE5\xA7\x8B\xE5\x86\x85\xE5\xAE\xB9\"" << std::endl;
    std::cout << "  Notepad-Esay.exe untitled" << std::endl;
    std::cout << "  Notepad-Esay.exe language en" << std::endl;
    std::cout << "  Notepad-Esay.exe save myfile.txt" << std::endl;
}

void createFile(const std::string& filename, const std::string& content) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cout << "Could not create file: " << filename << "\n";
        return;
    }
    
    // If content is provided, write it to the file
    if (!content.empty()) {
        file << content;
    }
    
    file.close();
    std::cout << "File created successfully: " << filename << "\n";
}

// Read all lines from a file
// Returns a vector of strings, one for each line in the file
// If the file cannot be opened, an empty vector is returned and an error message is printed
std::vector<std::string> readFileLines(const std::string& filename) {
    std::vector<std::string> lines;
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cout << "Could not open file: " << filename << "\n";
        return lines;
    }
    
    std::string line;
    while (std::getline(file, line)) {
        lines.push_back(line);
    }
    file.close();
    return lines;
}

// Edit a specific line in the vector of lines
// Parameters:
//   lines: vector of strings representing the file content
//   lineNumber: 1-based line number to edit
//   type: type of edit operation ("edit", "add", or "ledit")
//   content: content to apply in the edit operation
//   position: position for "ledit" operation (insertion point)
// Returns: true if the operation was successful, false otherwise
bool editLine(std::vector<std::string>& lines, int lineNumber, const std::string& type, const std::string& content, int position) {
    // Handle special case for empty files with add operation
    if (lines.empty() && type == "add" && lineNumber == 1) {
        // For empty file, add operation on line 1 creates the first line
        lines.push_back(content);
        return true;
    }
    
    // Check if line number is valid
    if (lineNumber < 1 || lineNumber > static_cast<int>(lines.size())) {
        std::cout << "Invalid line number. File has " << lines.size() << " lines.\n";
        return false;
    }
    
    // Perform the requested operation
    if (type == "edit") {
        // Replace the entire line
        lines[lineNumber - 1] = content;
    } else if (type == "add") {
        // Add content to the end of the specified line
        lines[lineNumber - 1] += content;
    } else if (type == "ledit") {
        // Insert content at the specified position in the line
        std::string& targetLine = lines[lineNumber - 1];
        if (position >= 0 && position <= static_cast<int>(targetLine.length())) {
            targetLine.insert(position, content);
        } else {
            std::cout << "Invalid position. Line has " << targetLine.length() << " characters.\n";
            return false;
        }
    } else {
        std::cout << "Invalid edit type. Use 'edit', 'add', or 'ledit'.\n";
        return false;
    }
    return true;
}

// Handle edit command with parameters

void handleEditCommand(int argc, char* argv[], const std::string& filename) {
    // Check if additional parameters for line editing are provided
    if (argc >= 6) {
        // Format: edit <filename> <line_number> <type> <content>
        // For ledit: edit <filename> <line_number> ledit <position> <content>
        int lineNumber = std::stoi(argv[3]);
        std::string type = argv[4];
        std::string content = "";
        
        // For ledit, we need an additional position parameter
        if (type == "ledit" && argc >= 7) {
            int position = std::stoi(argv[5]);
            content = argv[6];
            openFileAndEditLine(filename, lineNumber, type, content, position);
        } else if (type != "ledit" && argc >= 6) {
            content = argv[5];
            openFileAndEditLine(filename, lineNumber, type, content, 0);
        } else {
            openFile(filename);
        }
    } else {
        openFile(filename);
    }
}

// Handle edit line in file
void openFileAndEditLine(const std::string& filename, int lineNumber, const std::string& type, const std::string& content, int position) {
    // Read all lines from the file
    std::vector<std::string> lines = readFileLines(filename);
    if (lines.empty() && !std::ifstream(filename).good()) {
        return; // Error message already printed by readFileLines
    }
    
    // Edit the specified line
    if (!editLine(lines, lineNumber, type, content, position)) {
        return; // Error message already printed by editLine
    }
    
    // Save the modified content back to the file
    saveFile(filename, lines);
    
    std::cout << "File modified successfully: " << filename << "\n";
}

// Handle view command
void handleViewCommand(int argc, char* argv[]) {
    if (argc < 3) {
        std::cout << "Please specify a filename.\n";
        displayHelp();
        return;
    }
    
    std::string filename = argv[2];
    openFile(filename);
}

// Handle save command
void handleSaveCommand(int argc, char* argv[]) {
    if (argc < 3) {
        std::cout << "Please specify a filename.\n";
        displayHelp();
        return;
    }
    
    std::string filename = argv[2];
    std::vector<std::string> lines = readLinesFromConsole();
    saveFile(filename, lines);
}

// Handle create command
void handleCreateCommand(int argc, char* argv[]) {
    if (argc < 3) {
        std::cout << "Please specify a filename.\n";
        displayHelp();
        return;
    }
    
    std::string filename = argv[2];
    std::string content = "";
    
    // Check if optional content is provided
    if (argc >= 4) {
        content = argv[3];
    }
    
    createFile(filename, content);
}

// Handle untitled command
void handleUntitledCommand(int argc, char* argv[]) {
    // Create an untitled file in memory
    std::vector<std::string> lines;
    std::cout << "Untitled file created in memory.\n";
    std::cout << "Enter text (press Ctrl+Z followed by Enter to finish on Windows):\n";
    std::string line;
    while (std::getline(std::cin, line)) {
        lines.push_back(line);
    }
    
    // Display the content
    std::cout << "\n--- Untitled File Content ---\n";
    for (const auto& l : lines) {
        std::cout << l << "\n";
    }
    std::cout << "--- End of Content ---\n";
    
    // Ask if user wants to save
    std::cout << "Do you want to save this content? (y/n): ";
    std::string response;
    std::getline(std::cin, response);
    
    if (response == "y" || response == "Y") {
        std::cout << "Enter filename to save: ";
        std::string filename;
        std::getline(std::cin, filename);
        saveFile(filename, lines);
    } else {
        std::cout << "File not saved.\n";
    }
}

// Handle language command
void handleLanguageCommand(int argc, char* argv[]) {
    if (argc < 3) {
        std::cout << "Please specify a language (ch/en).\n";
        return;
    }
    
    std::string lang = argv[2];
    if (lang == "en") {
        language = 0; // English
        std::cout << "Language switched to English.\n";
    } else if (lang == "ch" || lang == "zh") {
        language = 1; // Chinese
        std::cout << "语言已切换为中文。\n";
    } else {
        std::cout << "Invalid language. Use 'en' for English or 'ch'/'zh' for Chinese.\n";
        return;
    }
    // Show help in the newly selected language
    displayHelp();
}

