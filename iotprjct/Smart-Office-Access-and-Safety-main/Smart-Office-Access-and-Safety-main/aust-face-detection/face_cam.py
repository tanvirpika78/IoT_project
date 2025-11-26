import os
import time
import cv2
import face_recognition
import numpy as np
import requests

# Folder containing known face images
KNOWN_FACES_DIR = "images2/"
CAMERA_URL = "http://172.20.10.5/cam-hi.jpg"  # Snapshot URL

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

while True:
    try:
        # Fetch frame with timeout
        headers = {'User-Agent': 'Mozilla/5.0'}
        resp = requests.get(CAMERA_URL, headers=headers, timeout=2)
        resp.raise_for_status()
        img_array = np.asarray(bytearray(resp.content), dtype=np.uint8)
        frame = cv2.imdecode(img_array, cv2.IMREAD_COLOR)
        if frame is None:
            continue

        # Convert to RGB
        rgb_frame = cv2.cvtColor(frame, cv2.COLOR_BGR2RGB)
        face_locations = face_recognition.face_locations(rgb_frame)
        face_encodings = face_recognition.face_encodings(rgb_frame, face_locations)

        for face_encoding, face_location in zip(face_encodings, face_locations):
            face_distances = face_recognition.face_distance(known_face_encodings, face_encoding)
            best_match_index = np.argmin(face_distances) if len(face_distances) > 0 else None
            name = ""
            match_percentage = 0

            if best_match_index is not None:
                match_percentage = (1 - face_distances[best_match_index]) * 100
                if match_percentage >= 60:
                    name = known_face_names[best_match_index]
                elif match_percentage < 40:
                    name = "Unknown"

            print(f"Detected: {name if name else 'Face Detected'}, Match Percentage: {match_percentage:.2f}%")
            top, right, bottom, left = face_location
            cv2.rectangle(frame, (left, top), (right, bottom), (0, 255, 0), 2)
            if name:
                cv2.putText(frame, f"{name} ({match_percentage:.2f}%)",
                            (left, top-10), cv2.FONT_HERSHEY_SIMPLEX, 0.5, (0,255,0), 2)

        cv2.imshow("Face Recognition", frame)
        if cv2.waitKey(1) & 0xFF == ord("q"):
            break

        time.sleep(0.1)  # small delay to reduce overload

    except requests.exceptions.RequestException as e:
        print("Error fetching frame:", e)
        time.sleep(0.5)  # wait before trying next frame

cv2.destroyAllWindows()
