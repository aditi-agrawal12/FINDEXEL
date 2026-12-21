#include <iostream>
#include <filesystem>
#include <fstream>
#include <string>
#include <cstdint>
#include <cstddef>
#include <vector>
#include <system_error>
#include <cctype>
#include <algorithm>
#include <utility>

namespace fs = std::filesystem;

class Document {
private:
    fs::path filePath;
    std::string fileName;
    std::string fileExtension;
    std::uintmax_t fileSize{};
    std::string content;

public:
    // Constructor
    Document(const fs::path& path)
        : filePath(path),
          fileName(path.filename().string()),
          fileExtension(path.extension().string()) {
    }

    // Getters
    const fs::path& getFilePath() const {
        return filePath;
    }

    const std::string& getFileName() const {
        return fileName;
    }

    const std::string& getFileExtension() const {
        return fileExtension;
    }

    std::uintmax_t getFileSize() const {
        return fileSize;
    }

    const std::string& getContent() const {
        return content;
    }

    // Setters
    void setContent(const std::string& newContent) {
        content = newContent;
    }

    void setFileSize(std::uintmax_t newSize) {
        fileSize = newSize;
    }
};

// Reads a file and stores its contents in the Document object
bool readFile(Document& doc) {

    std::ifstream file(doc.getFilePath(), std::ios::binary);

    if (!file.is_open()) {
        std::cerr << "Could not open the file: "
                  << doc.getFilePath() << '\n';
        return false;
    }

    std::error_code ec;
    std::uintmax_t size = fs::file_size(doc.getFilePath(), ec);

    if (ec) {
        std::cerr << "Could not get file size: "
                  << doc.getFilePath() << ": "
                  << ec.message() << '\n';
        return false;
    }

    doc.setFileSize(size);

    char buffer[1024];
    std::string content;

    while (file.read(buffer, sizeof(buffer)) || file.gcount() > 0) {
        content.append(
            buffer,
            static_cast<std::size_t>(file.gcount())
        );
    }

    if (file.bad()) {
        std::cerr << "Error while reading: "
                  << doc.getFilePath() << '\n';
        return false;
    }

    doc.setContent(content);

    return true;
}

int main() {

    fs::path directory = "sample_documents";

    std::vector<Document> documents;

    std::error_code ec;

    fs::recursive_directory_iterator it(directory, ec);
    fs::recursive_directory_iterator end;

    if (ec) {
        std::cerr << "Could not access directory: "
                  << directory << ": "
                  << ec.message() << '\n';
        return 1;
    }

    // Recursively scan the directory
    for (; it != end; ) {

        const auto& entry = *it;

        bool isRegularFile = entry.is_regular_file(ec);

        if (ec) {
            std::cerr << "Could not check if entry is a regular file: "
                      << entry.path() << ": "
                      << ec.message() << '\n';
            ec.clear();
        }
        else if (isRegularFile) {

            std::string extension =
                entry.path().extension().string();

            // Convert extension to lowercase
            std::transform(
                extension.begin(),
                extension.end(),
                extension.begin(),
                [](unsigned char c) {
                    return static_cast<char>(std::tolower(c));
                }
            );

            // Process only TXT and Markdown files
            if (extension == ".txt" || extension == ".md") {

                Document doc(entry.path());

                if (readFile(doc)) {
                    documents.push_back(std::move(doc));
                }
            }
        }

        // Move to the next directory entry
        it.increment(ec);

        if (ec) {
            std::cerr << "Directory traversal error: "
                      << ec.message() << '\n';
            break;
        }
    }

    // Output the details of the documents read
    for (const auto& doc : documents) {

        std::cout << "File Name: "
                  << doc.getFileName() << '\n';

        std::cout << "File Extension: "
                  << doc.getFileExtension() << '\n';

        std::cout << "File Size: "
                  << doc.getFileSize() << " bytes\n";

        std::cout << "Content Preview: "
                  << doc.getContent() << "\n\n";
    }

    return 0;
}