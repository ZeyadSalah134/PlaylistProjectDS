#include <iostream>
#include <string>
#include"surah.h"
#include"DLL.h"
#include"Playlist.h"
#include"All_Playlists.h"
#include <windows.h>
#include <mmsystem.h>
#include<conio.h>
#include<fstream>
using namespace std;

int main()
{
    All_Playlists all;
    bool exit = false;

    do{
        cout<<"-----------------------------------------------------------------------------------------------------------------"<<endl;
        cout<<"1.  Add a new playlist "<<endl;
        cout<<"2.  Add surah to an existing playlist "<<endl;
        cout<<"3.  Remove surah from an existing playlist "<<endl;
        cout<<"4.  Update the order of existing playlist "<<endl;
        cout<<"5.  Display all current playlists "<<endl;
        cout<<"6.  Display all playlist's surahs "<<endl;
        cout<<"7.  Display surah from specific playlist "<<endl;
        cout<<"8.  Play surahs from specific playlist "<<endl;
        cout<<"9.  Play ALL playlists sequentially (auto-switch when finished) "<<endl;
        cout<<"10. Save the playlist to an existing file "<<endl;
        cout<<"11. Load an existing playlist from a file "<<endl;
        cout<<"12. Remove an existing playlist "<<endl;
        cout<<"    Use < to play the previous surah"<<endl;
        cout<<"    Use > to play the next surah"<<endl;
        cout<<"    Use ^ to pause the current surah"<<endl;
        cout<<"    Use V to resume the current surah"<<endl;
        cout<<"    Press ESC to stop the surah "<<endl;
        cout<<"13. Exit"<<endl;
        cout<<"-----------------------------------------------------------------------------------------------------------------"<<endl;

        int choice;
        cout << "Enter your choice: ";
        cin>>choice;

        if (choice < 1 || choice > 13)
        {
            cout << "Please select a number between 1 and 13.\n";
            continue;
        }

        switch(choice)
        {
            case 1:
            {
                string name;
                cout<<"Enter the name of the playlist to add: ";
                cin>>name;
                Playlist p1(name);
                all.addPlaylist(p1);
                break;
            }

            case 2:
            {
                string name,reciter,type,path,playlistname;
                cout<<"Enter the name of the playlist to add the Surah: ";
                cin>>playlistname;
                Playlist *p=all.getPlaylistByName(playlistname);
                if(p==nullptr)
                    cout<<"There is no playlist with that name. "<<endl;
                else
                {
                    cout << "Enter the name of the surah: " <<"\n";
                    cin>>name;
                    cout << "Enter the name of the Reciter: " <<"\n";
                    cin>>reciter;
                    cout << "Enter the Type: " <<"\n";
                    cin>>type;
                    cout << "Enter the Path: " <<"\n";
                    cin>>path;
                    surah s(name,reciter,type,path);
                    p->addSurah(s);
                }
                break;
            }

            case 3:
            {
                int position;
                string playlistname;
                cout<<"Enter the name of the playlist to remove the Surah: ";
                cin>>playlistname;
                cout<<"Enter the position of the Surah in the playlist: ";
                cin>>position;
                Playlist *p=all.getPlaylistByName(playlistname);
                if(p!=nullptr)
                    p->removeSurah(position);
                else
                    cout<<"Playlist not found."<<endl;
                break;
            }

            case 4:
            {
                // Update order functionality - to be implemented
                cout << "This feature is not yet implemented." << endl;
                break;
            }

            case 5:
            {
                all.displayAllPlaylists();
                break;
            }

            case 6:
            {
                all.displayAllSurahsInPlaylists();
                break;
            }

            case 7:
            {
                string name;
                cout<<"Enter the name of the playlist to display its Surahs: ";
                cin>>name;
                Playlist *p=all.getPlaylistByName(name);
                if(p!=nullptr)
                    p->displaySurahs();
                else
                    cout<<"Playlist not found."<<endl;
                break;
            }

            case 8:
            {
                string name;
                cout<<"Enter the name of the playlist to play Surahs: ";
                cin>>name;
                Playlist *p=all.getPlaylistByName(name);
                if(p!=nullptr)
                    p->playSoundSurah();
                else
                    cout<<"Playlist not found."<<endl;
                break;
            }

            case 9:
            {
                // NEW FEATURE: Play all playlists sequentially
                all.playAllPlaylistsSequentially();
                break;
            }

            case 10:
            {
                string filename;
                cout<<"Enter the file name: ";
                cin>>filename;
                all.savePlaylistToFile(filename);
                break;
            }

            case 11:
            {
                string filename;
                cout<<"Enter the file name: ";
                cin>>filename;
                all.LoadPlaylist(filename);
                break;
            }

            case 12:
            {
                int pos;
                cout<<"Enter the position of the playlist to remove: ";
                cin>>pos;
                all.removePlaylist(pos);
                break;
            }

            case 13:
            {
                exit=true;
                break;
            }
        }
    } while(!exit);

    return 0;
}
