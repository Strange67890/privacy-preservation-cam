#include <opencv2/opencv.hpp>
#include <iostream>
#include <vector>

using namespace cv;
using namespace std;

int main() {
    // 1. Open Camera
    VideoCapture cap(0, CAP_DSHOW);
    if (!cap.isOpened()) {
        cout << "Error: Camera not found!" << endl;
        return -1;
    }

    // 2. Load BOTH Models (Frontal and Profile)
    CascadeClassifier faceCascadeFront;
    CascadeClassifier faceCascadeProfile;

    // UPDATE THESE PATHS WITH YOUR ACTUAL LOCATIONS
    string frontPath = "C:\\Users\\franklin\\Downloads\\New folder\\opencv\\sources\\data\\haarcascades\\haarcascade_frontalface_default.xml";
    string profilePath = "C:\\Users\\franklin\\Downloads\\New folder\\opencv\\sources\\data\\haarcascades\\haarcascade_profileface.xml";

    if (!faceCascadeFront.load(frontPath)) {
        cout << "Error: Could not load FRONTAL model." << endl; return -1;
    }
    if (!faceCascadeProfile.load(profilePath)) {
        cout << "Error: Could not load PROFILE model." << endl; return -1;
    }

    Mat frame, gray;
    vector<Rect> facesFront, facesProfile;

    cout << "Privacy Cam V2 (Multi-Angle) Started... Press 'ESC' to exit." << endl;

    while (true) {
        cap >> frame;
        if (frame.empty()) break;

        // Convert to grayscale for speed
        cvtColor(frame, gray, COLOR_BGR2GRAY);

        // Equalize histogram (Improves detection in bad lighting)
        equalizeHist(gray, gray);

        // 3. Detect Frontal Faces
        // minNeighbors=4 (Lower is more sensitive, Higher is more strict)
        faceCascadeFront.detectMultiScale(gray, facesFront, 1.1, 4, 0, Size(30, 30));

        // 4. Detect Profile (Side) Faces
        faceCascadeProfile.detectMultiScale(gray, facesProfile, 1.1, 4, 0, Size(30, 30));

        // 5. Combine and Blur (Frontal)
        for (size_t i = 0; i < facesFront.size(); i++) {
            Mat faceROI = frame(facesFront[i]);
            GaussianBlur(faceROI, faceROI, Size(51, 51), 0);
            rectangle(frame, facesFront[i], Scalar(0, 255, 0), 2); // Green Box
        }

        // 6. Combine and Blur (Profile)
        for (size_t i = 0; i < facesProfile.size(); i++) {
            Mat faceROI = frame(facesProfile[i]);
            GaussianBlur(faceROI, faceROI, Size(51, 51), 0);
            rectangle(frame, facesProfile[i], Scalar(255, 0, 0), 2); // Blue Box for Side view
        }

        // Flip image so it looks like a mirror (optional)
        flip(frame, frame, 1);

        imshow("Privacy Guard V2", frame);

        if (waitKey(1) == 27) break;
    }

    return 0;
}