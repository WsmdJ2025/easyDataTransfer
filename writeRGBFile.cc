```cpp
#include <iostream>
#include <fstream>
#include <glob.h>
#include <iomanip>
#include <sstream>

using namespace std;

int main()
{
    // ===== SETTINGS =====
    string imageDirectory = "./rgb/*.png";
    string outputFile = "rgb.txt";

    double framerate = 30.0;
    double timestep = 1.0 / framerate;

    // ====================

    glob_t glob_result;

    int return_value = glob(imageDirectory.c_str(), GLOB_TILDE, NULL, &glob_result);

    if(return_value != 0)
    {
        cerr << "Error: Could not read directory." << endl;
        return -1;
    }

    size_t fileCount = glob_result.gl_pathc;

    cout << "Found " << fileCount << " image files." << endl;

    // Open output file
    ofstream file(outputFile);

    if(!file.is_open())
    {
        cerr << "Error: Could not create output file." << endl;
        globfree(&glob_result);
        return -1;
    }

    // First 3 lines (TUM format style)
    file << "# color images" << endl;
    file << "# file: rgb.txt" << endl;
    file << "# timestamp filename" << endl;

    // Generate entries
    for(size_t i = 0; i < fileCount; i++)
    {
        double timestamp = (i + 1) * timestep;

        // Timestamp formatting:
        // 10 digits before decimal point
        // 6 digits after decimal point
        stringstream timestampStream;
        timestampStream << setw(10)
                        << setfill('0')
                        << fixed
                        << setprecision(6)
                        << timestamp;

        // Filename formatting:
        // test_0001.png
        stringstream filenameStream;
        filenameStream << "rgb/test_"
                       << setw(4)
                       << setfill('0')
                       << (i + 1)
                       << ".png";

        file << timestampStream.str()
             << " "
             << filenameStream.str()
             << endl;
    }

    file.close();

    globfree(&glob_result);

    cout << "rgb.txt successfully created." << endl;

    return 0;
}
```
