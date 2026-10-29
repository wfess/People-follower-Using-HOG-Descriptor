#include "HOG.h"

void people_follower() {
    cv::VideoCapture cap(0);

    if (!cap.isOpened()) {
        std::cerr << "Error: No se pudo abrir la cámara web." << std::endl;
        return;
    }

    cv::Mat frame;
    cv::namedWindow("Deteccion de Personas", cv::WINDOW_AUTOSIZE);

    cv::HOGDescriptor hog;
    hog.setSVMDetector(cv::HOGDescriptor::getDefaultPeopleDetector());

    // Almacena el último cuadro detectado para que no desaparezca en pantalla
    cv::Rect last_person_box;

    while (true) {
        cap >> frame;
        if (frame.empty()) {
            std::cerr << "Error: Fotograma vacío recibido." << std::endl;
            break;
        }

        std::vector<cv::Rect> found_locations;
        std::vector<double> weights;

        hog.detectMultiScale(frame, found_locations, weights, 0.0, cv::Size(8, 8), cv::Size(16, 16), 1.05, 2, false);

        // Si se detecta a alguien, actualizamos la posición del cuadro
        if (!found_locations.empty()) {
            cv::Rect r = found_locations[0];

            // Ajuste visual para ceñir el cuadro al cuerpo de la persona
            r.x += cvRound(r.width * 0.1);
            r.width = cvRound(r.width * 0.8);
            r.y += cvRound(r.height * 0.07);
            r.height = cvRound(r.height * 0.8);

            last_person_box = r & cv::Rect(0, 0, frame.cols, frame.rows);
        }

        // Siempre dibujamos el cuadro en pantalla (si existe alguna detección previa)
        if (last_person_box.area() > 0) {
            cv::rectangle(frame, last_person_box, cv::Scalar(0, 255, 0), 2);
        }

        cv::imshow("Deteccion de Personas", frame);

        if (cv::waitKey(30) == 27) { // Presiona ESC para salir
            break;
        }
    }

    cap.release();
    cv::destroyAllWindows();
}
