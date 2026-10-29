#include <iostream>
#include <fstream>

int *frames;
int *freq;
int *time_stamp;
int f;
int current_time = 0; 

int search(int targetPage) {
    for (int i = 0; i < f; ++i) {
        if (frames[i] == targetPage) {
            return i; 
        }
    }
    return -1; 
}

int findEmptyFrame() {
    for (int i = 0; i < f; ++i) {
        if (frames[i] == 0) { 
            return i;
        }
    }
    return -1; 
}

void algorithm(int requestedPage) {
    current_time++;
    std::cout << "Page " << requestedPage << " is requested.\n";
    
    int index = search(requestedPage);
    
    if (index != -1) {
        std::cout << "Requested page is already present\n";
        freq[index]++;
        time_stamp[index] = current_time;
    }
    else { // Page is NOT in a frame (Page Fault)
        int empty_index = findEmptyFrame();
        
        if (empty_index != -1) { // We have an empty frame
            std::cout << "Requested page is put at the empty frame " << empty_index << '\n';
            frames[empty_index] = requestedPage;
            freq[empty_index] = 1;                  // First time used
            time_stamp[empty_index] = current_time; // Set arrival time
        } 
        else { // Memory is full, we must find a victim
            int victim_index = 0;
            int min_freq = freq[0];
            int oldest_time = time_stamp[0];
            
            // Look through all frames to find the best victim
            for (int i = 1; i < f; ++i) {
                if (freq[i] < min_freq) {
                    min_freq = freq[i];
                    oldest_time = time_stamp[i];
                    victim_index = i;
                } 
                // LRU Tie-breaker: if frequencies are the same, check the time stamp
                else if (freq[i] == min_freq) {
                    if (time_stamp[i] < oldest_time) {
                        oldest_time = time_stamp[i];
                        victim_index = i;
                    }
                }
            }
            
            std::cout << "Requested Page " << requestedPage << " is replaced with victim page " << frames[victim_index] << '\n';
            
            // Replace the victim with the new page
            frames[victim_index] = requestedPage;
            freq[victim_index] = 1;                  // Reset frequency for the new page
            time_stamp[victim_index] = current_time; // Set time for the new page
        }
    }
    
    std::cout << "Frames = ";
    for (int i = 0; i < f; ++i) {
        std::cout << frames[i] << ' ';
    }
    std::cout << "\n\n";
}

int main() {
    std::ifstream fin("input.txt");
    fin >> f; // Number of frames
    
    // Create the parallel arrays
    frames = new int[f];
    freq = new int[f];
    time_stamp = new int[f];
    
    // Initialize all frames to 0 (meaning empty)
    for (int i = 0; i < f; i++) {
        frames[i] = 0;
        freq[i] = 0;
        time_stamp[i] = 0;
    }
    
    int requestedPage;
    while (fin >> requestedPage) {
        algorithm(requestedPage);
    }
    
    // Free the memory we asked for
    delete[] frames;
    delete[] freq;
    delete[] time_stamp;
    
    return 0;
}