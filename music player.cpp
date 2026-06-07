#include <iostream>
#include <vector>
#include <string>
#include <dirent.h>

using namespace std;

class MusicPlayer {
private:
    vector<string> songs;
    int currentTrack;

public:
    MusicPlayer() {
        currentTrack = 0;
    }

    void scanMusicFolder(string folderPath) {
        songs.clear();

        DIR *dir;
        struct dirent *entry;

        dir = opendir(folderPath.c_str());

        if (dir == NULL) {
            cout << "Cannot open folder!\n";
            return;
        }

        while ((entry = readdir(dir)) != NULL) {
            string fileName = entry->d_name;

            if (fileName.length() > 4) {
                string ext = fileName.substr(fileName.length() - 4);

                for (int i = 0; i < ext.length(); i++) {
                    ext[i] = tolower(ext[i]);
                }

                if (ext == ".mp3") {
                    songs.push_back(fileName);
                }
            }
        }

        closedir(dir);

        if (songs.empty()) {
            cout << "No MP3 files found.\n";
        } else {
            cout << songs.size() << " MP3 file(s) found.\n";
        }
    }

    void displaySongs() {
        if (songs.empty()) {
            cout << "No songs available.\n";
            return;
        }

        cout << "\nAvailable Songs:\n";

        for (int i = 0; i < songs.size(); i++) {
            cout << i + 1 << ". "
                 << songs[i]
                 << " (Duration: Unknown)\n";
        }
    }

    void play() {
        if (songs.empty()) {
            cout << "No songs available.\n";
            return;
        }

        cout << "Playing: " << songs[currentTrack] << endl;
    }

    void pause() {
        cout << "Paused.\n";
    }

    void nextTrack() {
        if (songs.empty()) {
            cout << "No songs available.\n";
            return;
        }

        currentTrack++;

        if (currentTrack >= songs.size()) {
            currentTrack = 0;
        }

        cout << "Now Playing: " << songs[currentTrack] << endl;
    }

    void previousTrack() {
        if (songs.empty()) {
            cout << "No songs available.\n";
            return;
        }

        currentTrack--;

        if (currentTrack < 0) {
            currentTrack = songs.size() - 1;
        }

        cout << "Now Playing: " << songs[currentTrack] << endl;
    }
};

int main() {
    MusicPlayer player;

    string folderPath;

    cout << "Enter folder path containing MP3 files:\n";
    getline(cin, folderPath);

    player.scanMusicFolder(folderPath);
    player.displaySongs();

    int choice;

    do {
        cout << "\n===== MUSIC PLAYER =====\n";
        cout << "1. Play\n";
        cout << "2. Pause\n";
        cout << "3. Next Track\n";
        cout << "4. Previous Track\n";
        cout << "5. Show Songs\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";

        cin >> choice;

        switch (choice) {
            case 1:
                player.play();
                break;

            case 2:
                player.pause();
                break;

            case 3:
                player.nextTrack();
                break;

            case 4:
                player.previousTrack();
                break;

            case 5:
                player.displaySongs();
                break;

            case 0:
                cout << "Goodbye!\n";
                break;

            default:
                cout << "Invalid choice.\n";
        }

    } while (choice != 0);

    return 0;
}