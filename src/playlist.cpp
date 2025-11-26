#include "Playlist.h"
#include"surah.h"
#include"windows.h"
#include<conio.h>
#include <mmsystem.h>

Playlist::Playlist(string name)
{
    playlist_name=name;
}

void Playlist::addSurah(const surah& newSurah)
{
    surahs.insertAtEnd(newSurah);
}

void Playlist::removeSurah(int pos)
{
    surahs.deleteAtSpecificPos(pos);
}

string Playlist::getname()const
{
    return playlist_name;
}

DLL<surah>& Playlist::getSurahs()
{
    return surahs;
}

void Playlist::displaySurahs()const
{
    Node<surah>*temp=surahs.gethead();
    if(temp==nullptr){
        cout<<"There is no surahs "<<endl;
        cout<<"----------------------------------------------------------------------------------------"<<endl;
    }
    else{
        cout<<"Name "<<setw(20)<<"Reciter"<<setw(20)<<"Type"<<setw(20)<<"Path"<<endl;
        cout<<"----------------------------------------------------------------------------------------"<<endl;
        while(temp){
            temp->data.display();
            temp=temp->next;
        }
    }
}

bool Playlist::playSoundSurah()
{
    Node<surah>*current=surahs.gethead();
    if(current==nullptr){
        cout<<"No surahs to play "<<endl;
        return true;
    }

    char key=0;
    bool isPaused=false;
    bool needToStartPlaying = true;
    DWORD pausePosition = 0; // Store position when paused

    while(true)
    {
        // Start playing new surah
        if(needToStartPlaying && !isPaused)
        {
            cout<<"\n=========================================="<<endl;
            cout<<">>> Now Playing: "<<current->data.getName()<<" <<<"<<endl;
            cout<<"=========================================="<<endl;
            string path = current->data.getPath();
            cout << "Reciter: " << current->data.getReciter() << endl;
            cout << "Path: " << path << endl;
            cout << "\nControls:"<<endl;
            cout << "  <  - Previous surah"<<endl;
            cout << "  >  - Next surah / Skip"<<endl;
            cout << "  ^  - Pause"<<endl;
            cout << "  V  - Resume"<<endl;
            cout << "  ESC - Stop playback"<<endl;
            cout<<endl;

            // Close any previous audio
            mciSendString("close myaudio", NULL, 0, NULL);

            // Open and play new audio using MPEGVideo for MP3 files
            string openCommand = "open \"" + path + "\" type mpegvideo alias myaudio";
            MCIERROR openError = mciSendString(openCommand.c_str(), NULL, 0, NULL);

            if(openError != 0)
            {
                // If mpegvideo fails, try waveaudio
                openCommand = "open \"" + path + "\" type waveaudio alias myaudio";
                openError = mciSendString(openCommand.c_str(), NULL, 0, NULL);

                if(openError != 0)
                {
                    cout << "Error: Could not open audio file!" << endl;
                    cout << "Make sure the file path is correct and the file format is supported." << endl;
                    return false;
                }
            }

            // Set volume to maximum
            mciSendString("setaudio myaudio volume to 1000", NULL, 0, NULL);

            // Play from the beginning or from pause position
            if(pausePosition > 0)
            {
                char seekCmd[256];
                sprintf(seekCmd, "seek myaudio to %lu", pausePosition);
                mciSendString(seekCmd, NULL, 0, NULL);
                pausePosition = 0;
            }

            mciSendString("play myaudio", NULL, 0, NULL);
            needToStartPlaying = false;
        }

        // Check for keyboard input
        if (kbhit())
        {
            key = getch();

            if(key == 27) // ESC - stop everything
            {
                mciSendString("stop myaudio", NULL, 0, NULL);
                mciSendString("close myaudio", NULL, 0, NULL);
                cout << "\n>>> Playback stopped by user <<<" << endl;
                return false;
            }
            else if(key == 77) // Right arrow - next surah
            {
                mciSendString("stop myaudio", NULL, 0, NULL);
                mciSendString("close myaudio", NULL, 0, NULL);

                if(current->next != nullptr)
                {
                    cout<<"\n>>> Skipping to next surah... <<<"<<endl;
                    Sleep(300);
                    current = current->next;
                    needToStartPlaying = true;
                    isPaused = false;
                    pausePosition = 0;
                }
                else
                {
                    cout<<"\n=========================================="<<endl;
                    cout<<">>> Last surah reached! <<<"<<endl;
                    cout<<">>> Playlist finished! <<<"<<endl;
                    cout<<"=========================================="<<endl;
                    Sleep(1500);
                    return true;
                }
            }
            else if(key == 75) // Left arrow - previous surah
            {
                mciSendString("stop myaudio", NULL, 0, NULL);
                mciSendString("close myaudio", NULL, 0, NULL);

                if(current->prev != nullptr)
                {
                    cout<<"\n>>> Going to previous surah... <<<"<<endl;
                    Sleep(300);
                    current = current->prev;
                    needToStartPlaying = true;
                    isPaused = false;
                    pausePosition = 0;
                }
                else
                {
                    cout<<"\n>>> This is the first surah, restarting it... <<<"<<endl;
                    Sleep(300);
                    needToStartPlaying = true;
                    isPaused = false;
                    pausePosition = 0;
                }
            }
            else if(key == 72) // Up arrow - pause
            {
                if(!isPaused)
                {
                    // Get current position before pausing
                    char posBuffer[128];
                    mciSendString("status myaudio position", posBuffer, sizeof(posBuffer), NULL);
                    pausePosition = atoi(posBuffer);

                    // Pause the audio
                    MCIERROR pauseError = mciSendString("pause myaudio", NULL, 0, NULL);

                    if(pauseError == 0)
                    {
                        isPaused = true;
                        cout << "\n[PAUSED] Press V to resume..." << endl;
                    }
                    else
                    {
                        cout << "\n[Error pausing audio]" << endl;
                    }
                }
            }
            else if(key == 80) // Down arrow - resume
            {
                if(isPaused)
                {
                    // Resume the audio from where it was paused
                    MCIERROR resumeError = mciSendString("resume myaudio", NULL, 0, NULL);

                    if(resumeError == 0)
                    {
                        cout << "\n[RESUMED]" << endl;
                        isPaused = false;
                        pausePosition = 0;
                    }
                    else
                    {
                        // If resume fails, try playing from the paused position
                        cout << "\n[RESUMING from position...]" << endl;
                        isPaused = false;
                        needToStartPlaying = true;
                    }
                }
            }

            key = 0;
        }

        // Check if audio finished playing (auto-advance)
        if(!isPaused && !needToStartPlaying)
        {
            char statusBuffer[128];
            MCIERROR statusError = mciSendString("status myaudio mode", statusBuffer, sizeof(statusBuffer), NULL);

            // Check if audio stopped (finished playing)
            if(statusError == 0 && strcmp(statusBuffer, "stopped") == 0)
            {
                // Audio finished!
                mciSendString("close myaudio", NULL, 0, NULL);

                if(current->next != nullptr)
                {
                    cout<<"\n>>> Surah finished! Auto-advancing to next surah... <<<"<<endl;
                    Sleep(1000);
                    current = current->next;
                    needToStartPlaying = true;
                    pausePosition = 0;
                }
                else
                {
                    // Last surah finished
                    cout<<"\n=========================================="<<endl;
                    cout<<">>> All surahs completed! <<<"<<endl;
                    cout<<">>> Playlist finished! <<<"<<endl;
                    cout<<"=========================================="<<endl;
                    Sleep(1500);
                    return true;
                }
            }
        }

        Sleep(100); // Check every 100ms to reduce CPU usage
    }
}

Playlist::~Playlist()
{}
