
//#include<opencv2/imgcodecs.hpp>
//#include<opencv2/highgui.hpp>
//#include<opencv2/imgproc.hpp>
//#include<opencv2/objdetect.hpp>
//#include<iostream>
//
//using namespace std;
//using namespace cv;
//
////void main() {
////	string path = "4 HACKERS SITTI 1.png";
////	Mat	img = imread(path);
////	imshow("Frame", img);
////	waitKey(0);
////}
//
//void main() {
//	VideoCapture video(0);
//	CascadeClassifier facedetect;
//	Mat img;
//	facedetect.load("haarcascade_frontalface_default.xml");
//
//	while (true) {
//		video.read(img);
//
//		vector<Rect> faces;
//
//		facedetect.detectMultiScale(img, faces, 1.3, 5);
//
//		cout << faces.size() << endl;
//
//		for (int i = 0; i < faces.size(); i++) {
//			rectangle(img, faces[i].tl(), faces[i].br(), Scalar(50, 50, 255), 3);
//			rectangle(img, Point(0, 0), Point(250, 70), Scalar(50, 50, 255), FILLED);
//			putText(img, to_string(faces.size()) + " Face Found", Point(10, 40), FONT_HERSHEY_DUPLEX, 1, Scalar(255, 255, 255), 1);
//		}
//
//
//		imshow("Frame", img);
//		waitKey(1);
//
//
//	}
//}
//#include<opencv2/imgcodecs.hpp>
//#include<opencv2/highgui.hpp>
//#include<opencv2/imgproc.hpp>
//#include<opencv2/objdetect.hpp>
//#include<iostream>
//
//using namespace std;
//using namespace cv;
//
//int main() {
//    // 1. Initialize Camera and Face Detector
//    VideoCapture video(0);
//    CascadeClassifier facedetect;
//    Mat img;
//
//    // Load the cascade (Ensure the XML file is in your project folder)
//    if (!facedetect.load("haarcascade_frontalface_default.xml")) {
//        cout << "Error: Could not load XML file." << endl;
//        return -1;
//    }
//
//    cout << "------------------------------------------------" << endl;
//    cout << "           DATA COLLECTOR STARTED               " << endl;
//    cout << "------------------------------------------------" << endl;
//    cout << "1. Look at the camera." << endl;
//    cout << "2. Ensure the green box is around your face." << endl;
//    cout << "3. Press 's' to save your Master Photo." << endl;
//
//    while (true) {
//        video.read(img);
//        if (img.empty()) break;
//
//        vector<Rect> faces;
//        facedetect.detectMultiScale(img, faces, 1.3, 5);
//
//        // If a face is found, draw the box
//        for (int i = 0; i < faces.size(); i++) {
//            rectangle(img, faces[i].tl(), faces[i].br(), Scalar(0, 255, 0), 3);
//
//            // Check for 's' key press inside the loop where we have the face coordinates
//            if (waitKey(1) == 's') {
//                // 1. Crop the face
//                Mat faceROI = img(faces[i]);
//
//                // 2. Convert to Grayscale (Better for matching)
//                cvtColor(faceROI, faceROI, COLOR_BGR2GRAY);
//
//                // 3. Resize to a standard 200x200 (CRITICAL for matching later)
//                resize(faceROI, faceROI, Size(200, 200));
//
//                // 4. Save the file
//                imwrite("master_face.jpg", faceROI);
//
//                cout << "SUCCESS: Photo saved as 'master_face.jpg'" << endl;
//                destroyAllWindows(); // Close the window
//                return 0; // Exit the program
//            }
//        }
//
//        imshow("Data Collector", img);
//
//        // Press 'q' to quit without saving
//        if (waitKey(1) == 'q') break;
//    }
//    return 0;
//}
//#include<opencv2/imgcodecs.hpp>
//#include<opencv2/highgui.hpp>
//#include<opencv2/imgproc.hpp>
//#include<opencv2/objdetect.hpp>
//#include<iostream>
//
//using namespace std;
//using namespace cv;
//
//int main() {
//    // 1. Setup Camera and Face Detection
//    VideoCapture video(0);
//    CascadeClassifier facedetect;
//    if (!facedetect.load("haarcascade_frontalface_default.xml")) {
//        cout << "Error: XML file missing." << endl;
//        return -1;
//    }
//
//    // 2. Load the Master Photo you just created
//    // We load it as GRAYSCALE because color makes matching harder
//    Mat masterFace = imread("master_face.jpg", IMREAD_GRAYSCALE);
//
//    // Safety Check: Did we find the photo?
//    if (masterFace.empty()) {
//        cout << "Error: 'master_face.jpg' not found! Check your folder." << endl;
//        return -1;
//    }
//
//    // We must ensure the master face is the size we expect (200x200)
//    // This matches the size we used in the Data Collector step.
//    resize(masterFace, masterFace, Size(200, 200));
//
//    Mat img, grayImg;
//
//    cout << "System Active. Press 'q' to quit." << endl;
//
//    while (true) {
//        video.read(img);
//        if (img.empty()) break;
//
//        // Convert current frame to Gray for processing
//        cvtColor(img, grayImg, COLOR_BGR2GRAY);
//
//        vector<Rect> faces;
//        facedetect.detectMultiScale(grayImg, faces, 1.3, 5);
//
//        for (int i = 0; i < faces.size(); i++) {
//
//            // 3. Process the Live Face
//            Mat liveFace = grayImg(faces[i]);
//
//            // CRITICAL: Resize live face to MATCH the master face size exactly
//            resize(liveFace, liveFace, Size(200, 200));
//
//            // 4. Compare (Template Matching)
//            Mat result;
//            // TM_CCOEFF_NORMED gives a score between -1 and 1.
//            // 1.0 means Perfect Match.
//            matchTemplate(liveFace, masterFace, result, TM_CCOEFF_NORMED);
//
//            double minVal, maxVal;
//            minMaxLoc(result, &minVal, &maxVal);
//
//            // 5. Check the Score
//            // 0.75 is the "Threshold".
//            // If Score > 0.75 -> It is YOU.
//            // If Score < 0.75 -> It is NOT you.
//            // (You can change 0.75 to 0.80 if it's too easy, or 0.60 if it's too hard)
//
//            bool isMatch = (maxVal > 0.75);
//
//            if (isMatch) {
//                // GREEN BOX (Verified)
//                rectangle(img, faces[i].tl(), faces[i].br(), Scalar(0, 255, 0), 3);
//                putText(img, "Identity Verified", Point(faces[i].x, faces[i].y - 10), FONT_HERSHEY_DUPLEX, 0.8, Scalar(0, 255, 0), 2);
//            }
//            else {
//                // RED BOX (Unknown)
//                rectangle(img, faces[i].tl(), faces[i].br(), Scalar(0, 0, 255), 3);
//                putText(img, "Unknown", Point(faces[i].x, faces[i].y - 10), FONT_HERSHEY_DUPLEX, 0.8, Scalar(0, 0, 255), 2);
//            }
//        }
//
//        imshow("Face Recognition System", img);
//
//        if (waitKey(1) == 'q') break;
//    }
//    return 0;
//}
//#include<opencv2/imgcodecs.hpp>
//#include<opencv2/highgui.hpp>
//#include<opencv2/imgproc.hpp>
//#include<opencv2/objdetect.hpp>
//#include<iostream>
//
//using namespace std;
//using namespace cv;
//
//int main() {
//    VideoCapture video(0);
//    CascadeClassifier facedetect;
//    if (!facedetect.load("haarcascade_frontalface_default.xml")) {
//        cout << "Error: XML file missing." << endl;
//        return -1;
//    }
//
//    Mat masterFace = imread("master_face.jpg", IMREAD_GRAYSCALE);
//    if (masterFace.empty()) {
//        cout << "Error: 'master_face.jpg' not found!" << endl;
//        return -1;
//    }
//    resize(masterFace, masterFace, Size(200, 200));
//
//    Mat img, grayImg;
//
//    // CHANGED: Lowered the threshold to 0.50 (50%) just to test
//    double threshold = 0.50;
//
//    while (true) {
//        video.read(img);
//        if (img.empty()) break;
//
//        cvtColor(img, grayImg, COLOR_BGR2GRAY);
//
//        vector<Rect> faces;
//        facedetect.detectMultiScale(grayImg, faces, 1.3, 5);
//
//        for (int i = 0; i < faces.size(); i++) {
//            Mat liveFace = grayImg(faces[i]);
//            resize(liveFace, liveFace, Size(200, 200));
//
//            Mat result;
//            matchTemplate(liveFace, masterFace, result, TM_CCOEFF_NORMED);
//
//            double minVal, maxVal;
//            minMaxLoc(result, &minVal, &maxVal);
//
//            // CHANGED: Calculate percentage for display
//            int matchPercent = (int)(maxVal * 100);
//
//            // Logic: If score > 50%, it's a match
//            bool isMatch = (maxVal > threshold);
//
//            Scalar color;
//            string text;
//
//            if (isMatch) {
//                color = Scalar(0, 255, 0); // Green
//                text = "Verified: " + to_string(matchPercent) + "%";
//            }
//            else {
//                color = Scalar(0, 0, 255); // Red
//                text = "Unknown: " + to_string(matchPercent) + "%";
//            }
//
//            rectangle(img, faces[i].tl(), faces[i].br(), color, 3);
//            putText(img, text, Point(faces[i].x, faces[i].y - 10), FONT_HERSHEY_DUPLEX, 0.8, color, 2);
//        }
//
//        imshow("Face Recognition Debug", img);
//        if (waitKey(1) == 'q') break;
//    }
//    return 0;
//}



//#define _CRT_SECURE_NO_WARNINGS 
//#include<opencv2/imgcodecs.hpp>
//#include<opencv2/highgui.hpp>
//#include<opencv2/imgproc.hpp>
//#include<opencv2/objdetect.hpp>
//#include<iostream>
//#include<fstream>
//#include<ctime>
//
//using namespace std;
//using namespace cv;
//
//// Helper: Get the full date and time (for the CSV file)
//string getCurrentDateTime() {
//    time_t now = time(0);
//    tm* ltm = localtime(&now);
//    char buffer[80];
//    strftime(buffer, 80, "%Y-%m-%d %H:%M:%S", ltm);
//    return string(buffer);
//}
//
//// Helper: Get ONLY the date (to check if we already marked today)
//string getJustDate() {
//    time_t now = time(0);
//    tm* ltm = localtime(&now);
//    char buffer[80];
//    strftime(buffer, 80, "%Y-%m-%d", ltm); // Only Year-Month-Day
//    return string(buffer);
//}
//
//void logAttendance(string name) {
//    ofstream file;
//    file.open("Attendance.csv", ios::app);
//    if (file.is_open()) {
//        file << name << "," << getCurrentDateTime() << endl;
//        file.close();
//        cout << " [SUCCESS] Attendance written to file!" << endl;
//    }
//}
//
//int main() {
//    VideoCapture video(0);
//    CascadeClassifier facedetect;
//    if (!facedetect.load("haarcascade_frontalface_default.xml")) {
//        cout << "Error: XML file missing." << endl;
//        return -1;
//    }
//
//    Mat masterFace = imread("master_face.jpg", IMREAD_GRAYSCALE);
//    if (masterFace.empty()) {
//        cout << "Error: 'master_face.jpg' not found!" << endl;
//        return -1;
//    }
//    resize(masterFace, masterFace, Size(200, 200));
//
//    Mat img, grayImg;
//    double threshold = 0.50;
//
//    // --- NEW LOGIC VARIABLE ---
//    string lastLoggedDate = "";
//    // --------------------------
//
//    cout << "Attendance System Running..." << endl;
//
//    while (true) {
//        video.read(img);
//        if (img.empty()) break;
//
//        cvtColor(img, grayImg, COLOR_BGR2GRAY);
//
//        vector<Rect> faces;
//        facedetect.detectMultiScale(grayImg, faces, 1.3, 5);
//
//        for (int i = 0; i < faces.size(); i++) {
//            Mat liveFace = grayImg(faces[i]);
//            resize(liveFace, liveFace, Size(200, 200));
//
//            Mat result;
//            matchTemplate(liveFace, masterFace, result, TM_CCOEFF_NORMED);
//
//            double minVal, maxVal;
//            minMaxLoc(result, &minVal, &maxVal);
//
//            bool isMatch = (maxVal > threshold);
//
//            if (isMatch) {
//                // Check if we have already marked attendance TODAY
//                string today = getJustDate();
//
//                if (lastLoggedDate != today) {
//                    // It's a new day (or first time running)! Mark it.
//                    logAttendance("AbdulRehman");
//                    lastLoggedDate = today; // Remember that we marked it today
//
//                    // Visual Feedback: Green Box
//                    rectangle(img, faces[i].tl(), faces[i].br(), Scalar(0, 255, 0), 3);
//                    putText(img, "Attendance Marked!", Point(faces[i].x, faces[i].y - 10), FONT_HERSHEY_DUPLEX, 0.8, Scalar(0, 255, 0), 2);
//                }
//                else {
//                    // Already marked today. Just show info, don't write to file.
//                    rectangle(img, faces[i].tl(), faces[i].br(), Scalar(255, 255, 0), 3); // Cyan color
//                    putText(img, "Already Marked", Point(faces[i].x, faces[i].y - 10), FONT_HERSHEY_DUPLEX, 0.8, Scalar(255, 255, 0), 2);
//                }
//            }
//            else {
//                rectangle(img, faces[i].tl(), faces[i].br(), Scalar(0, 0, 255), 3);
//                putText(img, "Unknown", Point(faces[i].x, faces[i].y - 10), FONT_HERSHEY_DUPLEX, 0.8, Scalar(0, 0, 255), 2);
//            }
//        }
//
//        imshow("Smart Attendance System", img);
//        if (waitKey(1) == 'q') break;
//    }
//    return 0;
//}
//#include<opencv2/imgcodecs.hpp>
//#include<opencv2/highgui.hpp>
//#include<opencv2/imgproc.hpp>
//#include<opencv2/objdetect.hpp>
//#include<iostream>

//using namespace std;
//using namespace cv;

//int main() {
//    // 1. Ask for the Name FIRST
//    string personName;
//    cout << "---------------------------------------" << endl;
//    cout << "      NEW TEAMMATE REGISTRATION        " << endl;
//    cout << "---------------------------------------" << endl;
//    cout << "Enter the name of the person: ";
//    cin >> personName; // Type name and press Enter
//
//    VideoCapture video(0);
//    CascadeClassifier facedetect;
//    if (!facedetect.load("haarcascade_frontalface_default.xml")) {
//        cout << "Error loading XML" << endl;
//        return -1;
//    }
//
//    Mat img;
//    cout << "\nCamera opening... Press 's' to save " << personName << "'s face." << endl;
//
//    while (true) {
//        video.read(img);
//        if (img.empty()) break;
//
//        vector<Rect> faces;
//        facedetect.detectMultiScale(img, faces, 1.3, 5);
//
//        for (int i = 0; i < faces.size(); i++) {
//            rectangle(img, faces[i].tl(), faces[i].br(), Scalar(0, 255, 0), 3);
//
//            if (waitKey(1) == 's') {
//                Mat faceROI = img(faces[i]);
//                cvtColor(faceROI, faceROI, COLOR_BGR2GRAY);
//                resize(faceROI, faceROI, Size(200, 200));
//
//                // Save with the name you typed!
//                string filename = personName + ".jpg";
//                imwrite(filename, faceROI);
//
//                cout << "SUCCESS: Saved " << filename << endl;
//                return 0;
//            }
//        }
//        imshow("Registration", img);
//        if (waitKey(1) == 'q') break;
//    }
//    return 0;
//}
#define _CRT_SECURE_NO_WARNINGS 
#include<opencv2/imgcodecs.hpp>
#include<opencv2/highgui.hpp>
#include<opencv2/imgproc.hpp>
#include<opencv2/objdetect.hpp>
#include<iostream>
#include<fstream>
#include<ctime>
#include<vector>
#include<map>

using namespace std;
using namespace cv;

// --- STEP 1: DEFINE THE TEAM ---
struct Person {
    string name;      // The name to show on screen/Excel
    string filename;  // The actual file on your computer
};

// We manually list them here so the code knows exactly which file belongs to whom
vector<Person> team = {
    { "AbdulRehman", "master_face.jpg" }, // Your file is named master_face.jpg
    { "Adeel",       "Muhammad.jpg"    }, // Adeel's file is Muhammad.jpg
    { "Qasim",       "Qasim.jpg"       }  // Qasim's file is Qasim.jpg
};
// -------------------------------

string getCurrentDateTime() {
    time_t now = time(0);
    tm* ltm = localtime(&now);
    char buffer[80];
    strftime(buffer, 80, "%Y-%m-%d %H:%M:%S", ltm);
    return string(buffer);
}

string getJustDate() {
    time_t now = time(0);
    tm* ltm = localtime(&now);
    char buffer[80];
    strftime(buffer, 80, "%Y-%m-%d", ltm);
    return string(buffer);
}

void logAttendance(string name) {
    ofstream file;
    // Open in append mode
    file.open("Attendance.csv", ios::app);

    if (file.is_open()) {
        file << name << "," << getCurrentDateTime() << endl;
        file.close();
        cout << " [SUCCESS] Attendance Saved: " << name << endl;
    }
    else {
        cout << " [ERROR] CLOSE THE EXCEL FILE! Cannot write data." << endl;
    }
}

int main() {
    VideoCapture video(0);
    CascadeClassifier facedetect;
    if (!facedetect.load("haarcascade_frontalface_default.xml")) {
        cout << "Error: XML file missing." << endl;
        return -1;
    }

    // 1. Load Photos based on the list above
    vector<Mat> masterFaces;
    // We need to keep track of valid users in case a file fails to load
    vector<string> validNames;

    for (const auto& person : team) {
        Mat m = imread(person.filename, IMREAD_GRAYSCALE);

        if (m.empty()) {
            cout << "ERROR: Could not load " << person.filename << " for " << person.name << endl;
        }
        else {
            resize(m, m, Size(200, 200));
            masterFaces.push_back(m);
            validNames.push_back(person.name); // Add to the "working" list
            cout << "Loaded: " << person.filename << " as " << person.name << endl;
        }
    }

    if (masterFaces.empty()) {
        cout << "CRITICAL: No photos loaded! Check filenames." << endl;
        return -1;
    }

    map<string, string> checkList;
    Mat img, grayImg;
    double threshold = 0.50;

    cout << "---------------------------------------" << endl;
    cout << "   SYSTEM RUNNING - CLOSE EXCEL NOW    " << endl;
    cout << "---------------------------------------" << endl;

    while (true) {
        video.read(img);
        if (img.empty()) break;

        cvtColor(img, grayImg, COLOR_BGR2GRAY);
        vector<Rect> faces;
        facedetect.detectMultiScale(grayImg, faces, 1.3, 5);

        for (int i = 0; i < faces.size(); i++) {
            Mat liveFace = grayImg(faces[i]);
            resize(liveFace, liveFace, Size(200, 200));

            string identifiedName = "Unknown";
            double highestScore = 0;

            // 2. Compare against the VALID loaded faces
            for (int j = 0; j < masterFaces.size(); j++) {
                Mat result;
                matchTemplate(liveFace, masterFaces[j], result, TM_CCOEFF_NORMED);
                double min, max;
                minMaxLoc(result, &min, &max);

                if (max > highestScore) {
                    highestScore = max;
                    if (highestScore > threshold) {
                        identifiedName = validNames[j];
                    }
                }
            }

            // 3. Handle Result
            if (identifiedName != "Unknown") {
                string today = getJustDate();

                Scalar color;
                string displayText;

                if (checkList[identifiedName] != today) {
                    // Log to File
                    logAttendance(identifiedName);
                    checkList[identifiedName] = today;

                    color = Scalar(0, 255, 0); // Green
                    displayText = "Welcome " + identifiedName;
                }
                else {
                    // Already Marked
                    color = Scalar(255, 255, 0); // Cyan
                    displayText = identifiedName + " (Marked)";
                }

                rectangle(img, faces[i].tl(), faces[i].br(), color, 3);
                putText(img, displayText, Point(faces[i].x, faces[i].y - 10), FONT_HERSHEY_DUPLEX, 0.8, color, 2);
            }
            else {
                rectangle(img, faces[i].tl(), faces[i].br(), Scalar(0, 0, 255), 3);
                putText(img, "Unknown", Point(faces[i].x, faces[i].y - 10), FONT_HERSHEY_DUPLEX, 0.8, Scalar(0, 0, 255), 2);
            }
        }

        imshow("Team Attendance", img);
        if (waitKey(1) == 'q') break;
    }
    return 0;
}