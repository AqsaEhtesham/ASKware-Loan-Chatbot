#pragma once
#include <iostream>
#include <filesystem>
#include <string>

using namespace std;
namespace fs = std::filesystem;

bool check_image_path(string& imagePath, string& appNumber)
{
    fs::path source = imagePath;

    // Create target folder inside project directory
    fs::path projectPath = fs::current_path();  // your project run directory
    fs::path appFolder = projectPath / appNumber;

    try {
        // Ensure folder exists
        fs::create_directories(appFolder);

        fs::path destination = appFolder / source.filename();

        // Copy image
        fs::copy_file(source, destination, fs::copy_options::overwrite_existing);

        cout << "\nImage copied successfully!\n";
        cout << "Saved at: " << destination << endl;
    }
    catch (const fs::filesystem_error& e) 
    {
        cerr << "\nError: " << e.what() << endl;
        return false;
    }

    return true;
}
