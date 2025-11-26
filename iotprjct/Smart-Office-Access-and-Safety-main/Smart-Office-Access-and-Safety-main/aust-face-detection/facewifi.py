import os
import time  # Import time module for sleep

import cv2
import face_recognition
import numpy as np
import requests
import serial


def load_known_faces():
    known_encodings = []
    known_names = []

    for filename in os.listdir("images2/"):
        img_path = os.path.join("images2/", filename)
        image = face_recognition.load_image_file(img_path)
        encodings = face_recognition.face_encodings(image)

        if encodings:
            known_encodings.append(encodings[0])
            known_names.append(os.path.splitext(filename)[0])

    return known_encodings, known_names


# Initialize serial communication
ser = serial.Serial("COM6", 115200)

# IP camera URL
CAMERA_URL = "http://172.20.10.5/cam-hi.jpg"

# Load known faces
known_face_encodings, known_face_names = load_known_faces()

while True:
    response = requests.get(CAMERA_URL)

    if response.status_code == 200:
        image_array = np.frombuffer(response.content, dtype=np.uint8)
        frame = cv2.imdecode(image_array, cv2.IMREAD_COLOR)
        rgb_frame = cv2.cvtColor(frame, cv2.COLOR_BGR2RGB)

        face_locations = face_recognition.face_locations(rgb_frame)
        face_encodings = face_recognition.face_encodings(rgb_frame, face_locations)

        for face_encoding, face_location in zip(face_encodings, face_locations):
            distances = face_recognition.face_distance(
                known_face_encodings, face_encoding
            )
            best_match_index = np.argmin(distances) if len(distances) > 0 else None

            match_percentage = 0
            detected_name = "Unknown"

            if best_match_index is not None:
                match_percentage = (1 - distances[best_match_index]) * 100

                if match_percentage > 60:
                    detected_name = known_face_names[best_match_index]
                elif 40 < match_percentage <= 60:
                    detected_name = None  # Ignore sending anything
                else:
                    detected_name = "Unknown"

            # Send detected name to Arduino only if it is not None
            if detected_name is not None:
                ser.write(f"{detected_name}\n".encode())
                print(
                    f"Match Percentage: {match_percentage:.2f}% - Name Sent: {detected_name}"
                )

            # Draw rectangle and display name
            top, right, bottom, left = face_location
            cv2.rectangle(frame, (left, top), (right, bottom), (0, 255, 0), 2)

            if detected_name is not None:
                cv2.putText(
                    frame,
                    detected_name,
                    (left, top - 10),
                    cv2.FONT_HERSHEY_SIMPLEX,
                    0.5,
                    (0, 255, 0),
                    2,
                )

            # Stop for 2 seconds after detecting a face
            time.sleep(2)

        cv2.imshow("Face Recognition", frame)

    if cv2.waitKey(1) & 0xFF == ord("q"):
        break

ser.close()
cv2.destroyAllWindows()
