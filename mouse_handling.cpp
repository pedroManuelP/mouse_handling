#include <iostream>
#include <opencv2/opencv.hpp>
#include <string>

using namespace std;
using namespace cv;

int brushSize = 10;
Scalar paint_color = Scalar(255, 0, 0);

void onMouse(int event, int x, int y, int flags, void *userdata){
    if((event == EVENT_MOUSEMOVE && (flags & EVENT_FLAG_LBUTTON))){
        Mat* image = (Mat*)userdata;
        circle(*image, Point2i(x,y), 1, paint_color, brushSize);
        imshow("mouse_handling", *image);
    }
    /*
    if(event == EVENT_LBUTTONDBLCLK){
        Mat* image = (Mat*)userdata;
        *image = (400, 400, CV_8UC3, Scalar(255,255,255));
        imshow("mouse_handling", *image);
        cout << "Desenho apagado." << endl;
    }
    */
}

int main(int argc, char** argv){
    // Criação da janela
    string windowName = "mouse_handling";
    namedWindow(windowName, WINDOW_AUTOSIZE);

    // Criação da imagem
    Mat image(400, 400, CV_8UC3, Scalar(255,255,255));
    if(!image.data){
        cout << "Falha em criar a imagem!" << endl;
        return -1;
    }

    setMouseCallback(windowName, onMouse, &image);

    imshow(windowName, image);
    while(true){
        int tecla = waitKey(30);
        //if(tecla >= 0) cout << tecla << endl; // Se alguma tecla foi pressionada, sai do loop
        switch(tecla){
            case(27):
            for(int i = 0;i < image.rows; i++){
                // Pega um ponteiro para a linha inteira (todos os canais B, G, R)
                uchar* ptr = image.ptr<uchar>(i);

                // O n├║mero total de elementos nessa linha ├® colunas * canais (3)
                int total_elementos = image.cols * image.channels();

                for(int j = 0; j < total_elementos; j++){
                    ptr[j] = 255;
                }
            }
            imshow("mouse_handling", image);
            cout << "Desenho apagado." << endl;
            break;

            case(49):
            cout << "Red brush" << endl;
            paint_color = Scalar(0, 0, 255);
            break;

            case(50):
            cout << "Green brush" << endl;
            paint_color = Scalar(0, 255, 0);
            break;

            case(51):
            cout << "Blue brush" << endl;
            paint_color = Scalar(255, 0, 0);
            break;

            case(61):
            brushSize++;
            cout << "Brush size: " << brushSize << endl;
            break;

            case(45):
            brushSize--;
            cout << "Brush size: " << brushSize << endl;
            break;

            default:
            break;
        }
        if(getWindowProperty(windowName, WND_PROP_VISIBLE) < 1) break;
    }
    return 0;
}