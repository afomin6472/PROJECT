# PING DETECTOR V3

CSC-115-01 Final Project
Developed by Artem Fomin and Yanis Mezine

# Project Description

Ping Detector is a C++ program designed to monitor network ping activity on Windows.
The program checks incoming and outgoing ICMP ping requests and replies over a 15-second period. It displays network statistics and warns the user if unusual ping traffic is detected.

# Features

Monitors incoming and outgoing ping requests.
Monitors incoming and outgoing ping replies.
Displays network traffic statistics.
Detects unusually high ping activity.
Includes a menu for different options.
Allows users to save results to a text file.
Includes input validation and error handling.

# C++ Concepts Used

Variables and data types
Functions and pass by reference
If-else statements
Switch statements
For, while, and do-while loops
Arrays
File handling
Input validation

# How to Run

This program is designed for Windows.
Download the Project.cpp file.
Open Command Prompt in the project folder.

# Compile the program using:

g++ Project.cpp -o Project.exe -liphlpapi

# Run the program:

Project.exe
Select an option from the menu.

# How to Test

Open two Command Prompt windows.
In the first window, enter:
ping -t 8.8.8.8
In the second window, run the Ping Detector program.
Start monitoring and check the results after 15 seconds.
Press Ctrl + C to stop the ping command.

# Limitations

The program monitors ICMP statistics for IPv4 on Windows. It uses basic traffic thresholds to identify unusual activity. A warning does not necessarily mean that a DDoS attack is happening.
