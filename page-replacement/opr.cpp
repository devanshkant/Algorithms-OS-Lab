#include <iostream>
#include <fstream>

int *frames;
int *ref_string; // To store all the page requests
int f;           // Number of frames
int n;           // Total number of page requests

// Returns the index of the page if found, or -1 if not found
int search(int targetPage) {
    for (int i = 0; i < f; ++i) {
        if (frames[i] == targetPage) {
            return i;
        }
    }
    return -1;
}

// Returns the index of the first empty frame, or -1 if full
int findEmptyFrame() {
    for (int i = 0; i < f; ++i) {
        if (frames[i] == 0) {
            return i;
        }
    }
    return -1;
}

// Looks into the future to find the best page to replace
int findOptimalVictim(int current_req_index) {
    int farthest_index = -1;
    int victim_frame = -1;

    // Check every page currently in the frames
    for (int i = 0; i < f; ++i) {
        int page_in_frame = frames[i];
        int next_use = -1; // -1 means it is never used again

        // Look ahead in the reference string
        for (int j = current_req_index + 1; j < n; ++j) {
            if (ref_string[j] == page_in_frame) {
                next_use = j; // We found when it will be used next
                break;
            }
        }

        // If the page is NEVER used again, it is the perfect victim. 
        // We can stop searching and return it immediately.
        if (next_use == -1) {
            return i;
        }

        // Keep track of the page that is used farthest in the future
        if (next_use > farthest_index) {
            farthest_index = next_use;
            victim_frame = i;
        }
    }

    return victim_frame;
}

void algorithm(int current_req_index) {
    int requestedPage = ref_string[current_req_index];
    std::cout << "Page " << requestedPage << " is requested.\n";

    int index = search(requestedPage);

    if (index != -1) { 
        // Page is already in a frame
        std::cout << "Requested page is already present\n";
    } 
    else { 
        // Page is NOT in a frame (Page Fault)
        int empty_index = findEmptyFrame();

        if (empty_index != -1) { 
            // We have an empty frame
            std::cout << "Requested page is put at the empty frame " << empty_index << '\n';
            frames[empty_index] = requestedPage;
        } 
        else { 
            // Memory is full, we must find the optimal victim
            int victim_index = findOptimalVictim(current_req_index);
            
            std::cout << "Requested Page " << requestedPage << " is replaced with victim page " << frames[victim_index] << '\n';
            
            // Replace the victim with the new page
            frames[victim_index] = requestedPage;
        }
    }

    // Print current memory frames
    std::cout << "Frames = ";
    for (int i = 0; i < f; ++i) {
        std::cout << frames[i] << ' ';
    }
    std::cout << "\n\n";
}

int main() {
    // PASS 1: Count how many page requests we have in the file
    std::ifstream fin("input.txt");
    fin >> f; // Read number of frames
    
    n = 0;
    int temp;
    while (fin >> temp) {
        n++;
    }
    fin.close(); // Close the file

    // PASS 2: Read the actual requests into our array
    ref_string = new int[n];
    fin.open("input.txt");
    fin >> f; // Read frames again to skip it
    
    for (int i = 0; i < n; ++i) {
        fin >> ref_string[i];
    }
    fin.close();

    // Create and initialize the frames array
    frames = new int[f];
    for (int i = 0; i < f; i++) {
        frames[i] = 0;
    }

    // Run the algorithm for every page request
    for (int i = 0; i < n; ++i) {
        algorithm(i);
    }

    // Free the memory we asked for
    delete[] frames;
    delete[] ref_string;

    return 0;
}