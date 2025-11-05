#include <FL/Fl.H>
#include "gui/main_window.h"
#include <curl/curl.h>

int main(int argc, char** argv) {
    // Initialiser libcurl (nécessaire pour les threads)
    curl_global_init(CURL_GLOBAL_DEFAULT);

    // Créer la fenêtre principale
    simbase::MainWindow* window = new simbase::MainWindow(820, 700, "Simbase Activator");
    window->show(argc, argv);

    // Boucle principale FLTK
    int result = Fl::run();

    // Nettoyer libcurl
    curl_global_cleanup();

    return result;
}
