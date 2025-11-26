import os
import cv2
import face_recognition
import numpy as np

# Folder containing known face images
KNOWN_FACES_DIR = "images2/"

def load_known_faces():
    known_encodings = []
    known_names = []

    for filename in os.listdir(KNOWN_FACES_DIR):
        img_path = os.path.join(KNOWN_FACES_DIR, filename)
        image = face_recognition.load_image_file(img_path)
        encodings = face_recognition.face_encodings(image)

        if encodings:
            known_encodings.append(encodings[0])
            known_names.append(os.path.splitext(filename)[0])

    return known_encodings, known_names

# Load known faces
known_face_encodings, known_face_names = load_known_faces()

# Initialize webcam (0 = default laptop camera)
video_capture = cv2.VideoCapture(0)

while True:
    ret, frame = video_capture.read()
    if not ret:
        print("Failed to grab frame from webcam")
        break

    # Convert frame to RGB
    rgb_frame = cv2.cvtColor(frame, cv2.COLOR_BGR2RGB)

    # Detect faces and encode them
    face_locations = face_recognition.face_locations(rgb_frame)
    face_encodings = face_recognition.face_encodings(rgb_frame, face_locations)

    for face_encoding, face_location in zip(face_encodings, face_locations):
        face_distances = face_recognition.face_distance(
            known_face_encodings, face_encoding
        )
        best_match_index = (
            np.argmin(face_distances) if len(face_distances) > 0 else None
        )

        name = ""
        match_percentage = 0

        if best_match_index is not None:
            match_percentage = (1 - face_distances[best_match_index]) * 100

            if match_percentage >= 60:
                name = known_face_names[best_match_index]
            elif match_percentage < 40:
                name = "Unknown"

        # Print match percentage in terminal
        print(
            f"Detected: {name if name else 'Face Detected'}, Match Percentage: {match_percentage:.2f}%"
        )

        # Draw rectangle and name
        top, right, bottom, left = face_location
        cv2.rectangle(frame, (left, top), (right, bottom), (0, 255, 0), 2)

        if name:
            cv2.putText(
                frame,
                f"{name} ({match_percentage:.2f}%)",
                (left, top - 10),
                cv2.FONT_HERSHEY_SIMPLEX,
                0.5,
                (0, 255, 0),
                2,
            )

    # Show video frame
    cv2.imshow("Face Recognition", frame)

    # Press 'q' to quit
    if cv2.waitKey(1) & 0xFF == ord("q"):
        break

# Release the webcam and close windows
video_capture.release()
cv2.destroyAllWindows()
