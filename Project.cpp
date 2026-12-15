#include <iostream>
#include <fstream>
#include <string>
#include <winsock2.h>
#include <windows.h>
#include <iphlpapi.h>

using namespace std;

// Function prototypes
bool getPingStats(unsigned long &, unsigned long &,
                  unsigned long &, unsigned long &);

void showReport(unsigned long results[]);
string checkTraffic(unsigned long results[]);

int main() {

    unsigned long received1 = 0, sent1 = 0;
    unsigned long received2 = 0, sent2 = 0;

    unsigned long replies1 = 0, replies2 = 0;
    unsigned long sentReplies1 = 0, sentReplies2 = 0;

    unsigned long received = 0, sent = 0;
    unsigned long replies = 0, sentReplies = 0;

    // Array for the last monitoring results
    unsigned long results[4] = {0, 0, 0, 0};
    bool hasResults = false;
    int choice = 0;

    cout << "========================================" << endl;
    cout << "      PING DETECTOR - V3" << endl;
    cout << "========================================" << endl;

    do {
        cout << "\n1. Start Ping Monitoring" << endl;
        cout << "2. View Previous Results" << endl;
        cout << "3. Save Report to File" << endl;
        cout << "4. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        // Input validation
        while (cin.fail() || choice < 1 || choice > 4) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid choice. Enter 1 to 4: ";
            cin >> choice;
        }

        switch (choice) {

        case 1:
            // First network check
            if (!getPingStats(received1, sent1, replies1, sentReplies1)) {
                cout << "Unable to read Windows ping statistics." << endl;
                break;
            }

            cout << "Checking ping traffic for 15 seconds..." << endl;
            Sleep(15000);

            // Second network check
            if (!getPingStats(received2, sent2, replies2, sentReplies2)) {
                cout << "Unable to read Windows ping statistics." << endl;
                break;
            }

            //=========================== Process Section ==========================
            received = 0;
            sent = 0;
            replies = 0;
            sentReplies = 0;

            if (received2 >= received1)
                received = received2 - received1;

            if (sent2 >= sent1)
                sent = sent2 - sent1;

            if (replies2 >= replies1)
                replies = replies2 - replies1;

            if (sentReplies2 >= sentReplies1)
                sentReplies = sentReplies2 - sentReplies1;

            results[0] = received;
            results[1] = sent;
            results[2] = replies;
            results[3] = sentReplies;
            hasResults = true;

            showReport(results);
            break;

        case 2:
            if (hasResults)
                showReport(results);
            else
                cout << "No previous results. Start monitoring first." << endl;
            break;

        case 3:
            if (!hasResults) {
                cout << "No results to save. Start monitoring first." << endl;
                break;
            }

            {
                ofstream file("ping_report.txt");

                if (!file) {
                    cout << "Unable to create report file." << endl;
                    break;
                }

                string names[4] = {
                    "Incoming Ping Requests: ",
                    "Outgoing Ping Requests: ",
                    "Incoming Ping Replies: ",
                    "Outgoing Ping Replies: "
                };

                file << "PING DETECTOR - V3 REPORT" << endl;
                file << "Monitoring period: 15 seconds" << endl;

                for (int i = 0; i < 4; i++) {
                    file << names[i] << results[i] << endl;
                }

                file << "Detection: " << checkTraffic(results) << endl;
                file.close();
                cout << "Report saved to ping_report.txt" << endl;
            }
            break;

        case 4:
            cout << "Exiting Ping Detector." << endl;
            break;
        }

    } while (choice != 4);

    return 0;
}


//=========================== Output Section ==========================

void showReport(unsigned long results[]) {

    string names[4] = {
        "Incoming Ping Requests: ",
        "Outgoing Ping Requests: ",
        "Incoming Ping Replies: ",
        "Outgoing Ping Replies: "
    };

    string details[4] = {
        "Other computers pinging YOUR computer.",
        "YOUR computer pinging other computers.",
        "Other computers answering YOUR pings.",
        "YOUR computer answering other computers' pings."
    };

    cout << "\n========================================" << endl;
    cout << "           PING TRAFFIC REPORT" << endl;
    cout << "========================================" << endl;

    for (int i = 0; i < 4; i++) {
        cout << "\n" << names[i] << results[i] << endl;
        cout << details[i] << endl;
    }

    cout << "\n========================================" << endl;
    cout << "           DETECTION RESULTS" << endl;
    cout << "========================================" << endl;
    cout << checkTraffic(results) << endl;
}


//=========================== Detection Section ==========================

string checkTraffic(unsigned long results[]) {

    unsigned long received = results[0];
    unsigned long sent = results[1];
    unsigned long replies = results[2];

    if (received >= 50)
        return "WARNING: Possible incoming ping flood!";

    else if (sent >= 50)
        return "WARNING: Unusually high outgoing ping traffic!";

    else if (replies >= 50)
        return "High incoming ping reply traffic detected.";

    else if (received >= 3)
        return "Repeated incoming ping traffic detected.";

    else if (sent >= 3)
        return "Repeated outgoing ping traffic detected.";

    else if (replies >= 3)
        return "Repeated incoming ping replies detected.";

    else
        return "No unusual ping activity detected.";
}


//=========================== Network Functions ==========================

bool getPingStats(unsigned long &received,
                  unsigned long &sent,
                  unsigned long &replies,
                  unsigned long &sentReplies) {

    MIB_ICMP_EX stats;

    if (GetIcmpStatisticsEx(&stats, AF_INET) != NO_ERROR) {
        return false;
    }

    // Type 8 = Ping Request
    // Type 0 = Ping Reply

    received = stats.icmpInStats.rgdwTypeCount[8];
    sent = stats.icmpOutStats.rgdwTypeCount[8];

    replies = stats.icmpInStats.rgdwTypeCount[0];
    sentReplies = stats.icmpOutStats.rgdwTypeCount[0];

    return true;
}

// By Yanis & Artem
