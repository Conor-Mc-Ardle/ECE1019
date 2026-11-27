#include <iostream>
#include <string>
using namespace std;

class Artist {
    private:
        string name;
        string spotifyArtistID;

    public:
        Artist(const string& name, const string& spotifyArtistID)
            : name(name), spotifyArtistID(spotifyArtistID) {}

        void print() const {
            cout << name << " (Spotify ID: " << spotifyArtistID << ")";
        }

        string getName() const {
            return name;
        }
};

class Song {
    private:
        Artist artist;
        string title;
        int durationSeconds;

    public:
    Song(const Artist& artist, const string& title, int durationSeconds)
        : artist(artist), title(title), durationSeconds(durationSeconds) {}

    void print() const {
        cout << "\"" << title << "\" by ";
        artist.print();
        cout << ", " << durationSeconds / 60 << ":" << (durationSeconds % 60 < 10 ? "0" : "")
        << durationSeconds % 60 << endl;
    }

    const Artist& getArtist() const {
        return artist;
    }
};

void printartistssongs(const Song songs[], int lenght, const string& artistName) {
    for (int i = 0; i < lenght; i++) {
        if (songs[i].getArtist().getName() == artistName) {
            songs[i].print();
        }
    }
}

int main() {
    Artist hozier("Hozier", "2FXC3k01G6Gw61bmprjgqS");
    Artist coldplay("Coldplay", "4gzpq5DPGxSnKTe4SA8HAU");
    Artist kings_of_leon("Kings of Leon", "4gzpq5DPGxSnKTe4SA8HAU");

    Song songs[] = {
        Song(hozier, "Work Song", 238),
        Song(hozier, "Jackie and Willson", 219),
        Song(coldplay, "Clocks", 307),
        Song(coldplay, "The Scientist", 309),
        Song(kings_of_leon, "Pyro", 250)
    };
    int numSongs = sizeof(songs) / sizeof(songs[0]);

    cout << "Songs by Hozier:" << endl;
    printartistssongs(songs, numSongs, "Hozier");

    cout << "\nSongs by Coldplay:" << endl;
    printartistssongs(songs, numSongs, "Coldplay");

    cout << "\nSongs by Kings of Leon:" << endl;
    printartistssongs(songs, numSongs, "Kings of Leon");

}