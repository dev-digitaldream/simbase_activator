#include "main_window.h"
#include <FL/Fl.H>
#include <FL/Fl_Box.H>
#include <FL/fl_ask.H>
#include <fstream>
#include <sstream>
#include <ctime>
#include <iomanip>

namespace simbase {

MainWindow::MainWindow(int w, int h, const char* title)
    : Fl_Window(w, h, title) {

    int y = 10;
    int margin = 10;
    int input_height = 30;
    int label_height = 20;

    // Titre
    Fl_Box* title_box = new Fl_Box(margin, y, w - 2*margin, 30, "Simbase Activator - C++ Edition");
    title_box->box(FL_NO_BOX);
    title_box->labelfont(FL_BOLD);
    title_box->labelsize(16);
    y += 40;

    // --- Configuration API ---
    Fl_Box* api_config_label = new Fl_Box(margin, y, w - 2*margin, label_height, "Configuration API");
    api_config_label->box(FL_FLAT_BOX);
    api_config_label->color(FL_LIGHT2);
    api_config_label->align(FL_ALIGN_LEFT | FL_ALIGN_INSIDE);
    y += label_height + 5;

    // Clé API
    new Fl_Box(margin, y, 120, input_height, "Clé API:");
    api_token_input_ = new Fl_Secret_Input(margin + 125, y, 250, input_height);
    api_token_input_->tooltip("Votre clé API Simbase (sk_live_***)");

    // URL de base
    new Fl_Box(margin + 390, y, 80, input_height, "URL API:");
    base_url_input_ = new Fl_Input(margin + 475, y, 315, input_height);
    base_url_input_->value("https://api.simbase.com");
    y += input_height + 5;

    // Version API
    new Fl_Box(margin, y, 120, input_height, "Version API:");
    api_version_choice_ = new Fl_Choice(margin + 125, y, 100, input_height);
    api_version_choice_->add("v1");
    api_version_choice_->add("v2");
    api_version_choice_->value(0);

    // Type d'auth
    new Fl_Box(margin + 240, y, 135, input_height, "Authentification:");
    auth_type_choice_ = new Fl_Choice(margin + 380, y, 200, input_height);
    auth_type_choice_->add("Bearer Token");
    auth_type_choice_->add("X-API-Key");
    auth_type_choice_->value(0);
    y += input_height + 5;

    // Path template
    new Fl_Box(margin, y, 120, input_height, "Endpoint:");
    path_template_input_ = new Fl_Input(margin + 125, y, 665, input_height);
    path_template_input_->value("/{version}/sims/{iccid}");
    path_template_input_->tooltip("Utilisez {version} et {iccid}");
    y += input_height + 15;

    // --- CSV ---
    Fl_Box* csv_label = new Fl_Box(margin, y, w - 2*margin, label_height, "Import CSV");
    csv_label->box(FL_FLAT_BOX);
    csv_label->color(FL_LIGHT2);
    csv_label->align(FL_ALIGN_LEFT | FL_ALIGN_INSIDE);
    y += label_height + 5;

    // Sélection fichier
    new Fl_Box(margin, y, 120, input_height, "Fichier CSV:");
    csv_path_input_ = new Fl_Input(margin + 125, y, 450, input_height);
    csv_path_input_->readonly(1);
    choose_csv_btn_ = new Fl_Button(margin + 580, y, 210, input_height, "Choisir un fichier...");
    choose_csv_btn_->callback(onChooseCSV, this);
    y += input_height + 5;

    // Mode simulation
    dry_run_check_ = new Fl_Check_Button(margin + 125, y, 300, input_height, "Mode simulation (aucun appel API)");
    dry_run_check_->value(1);
    y += input_height + 10;

    // Boutons d'action
    preview_btn_ = new Fl_Button(margin, y, 150, 35, "Prévisualiser");
    preview_btn_->callback(onPreview, this);
    preview_btn_->color(FL_DARK2);
    preview_btn_->labelcolor(FL_WHITE);

    process_btn_ = new Fl_Button(margin + 160, y, 150, 35, "Traiter les SIM");
    process_btn_->callback(onProcess, this);
    process_btn_->color(FL_BLUE);
    process_btn_->labelcolor(FL_WHITE);

    export_btn_ = new Fl_Button(margin + 320, y, 150, 35, "Exporter résultats");
    export_btn_->callback(onExport, this);
    export_btn_->color(FL_DARK3);
    export_btn_->labelcolor(FL_WHITE);
    y += 45;

    // --- Prévisualisation ---
    Fl_Box* preview_label = new Fl_Box(margin, y, w - 2*margin, label_height, "Prévisualisation");
    preview_label->box(FL_FLAT_BOX);
    preview_label->color(FL_LIGHT2);
    preview_label->align(FL_ALIGN_LEFT | FL_ALIGN_INSIDE);
    y += label_height + 5;

    preview_buffer_ = new Fl_Text_Buffer();
    preview_display_ = new Fl_Text_Display(margin, y, w - 2*margin, 100);
    preview_display_->buffer(preview_buffer_);
    preview_display_->textfont(FL_COURIER);
    preview_display_->textsize(12);
    y += 105;

    // --- Journal ---
    Fl_Box* log_label = new Fl_Box(margin, y, w - 2*margin, label_height, "Journal");
    log_label->box(FL_FLAT_BOX);
    log_label->color(FL_LIGHT2);
    log_label->align(FL_ALIGN_LEFT | FL_ALIGN_INSIDE);
    y += label_height + 5;

    log_buffer_ = new Fl_Text_Buffer();
    log_display_ = new Fl_Text_Display(margin, y, w - 2*margin, h - y - margin);
    log_display_->buffer(log_buffer_);
    log_display_->textfont(FL_COURIER);
    log_display_->textsize(12);
    log_display_->color(FL_BLACK);
    log_display_->textcolor(FL_GREEN);

    end();
    resizable(this);

    log("Application démarrée. Bienvenue!");
}

MainWindow::~MainWindow() {
    delete log_buffer_;
    delete preview_buffer_;
}

void MainWindow::log(const std::string& message) {
    auto now = std::time(nullptr);
    auto tm = *std::localtime(&now);
    std::ostringstream oss;
    oss << "[" << std::put_time(&tm, "%H:%M:%S") << "] " << message << "\n";
    log_buffer_->append(oss.str().c_str());
    log_display_->scroll(log_buffer_->length(), 0);
}

void MainWindow::clearLog() {
    log_buffer_->text("");
}

APIConfig MainWindow::getAPIConfig() const {
    APIConfig config;
    config.api_token = api_token_input_->value() ? api_token_input_->value() : "";
    config.base_url = base_url_input_->value() ? base_url_input_->value() : "";
    config.api_version = (api_version_choice_->value() == 0) ? "v1" : "v2";
    config.auth_type = (auth_type_choice_->value() == 0) ? AuthType::Bearer : AuthType::XApiKey;
    config.path_template = path_template_input_->value() ? path_template_input_->value() : "";
    return config;
}

void MainWindow::onChooseCSV(Fl_Widget* w, void* data) {
    auto* window = static_cast<MainWindow*>(data);
    window->chooseCSVFile();
}

void MainWindow::onPreview(Fl_Widget* w, void* data) {
    auto* window = static_cast<MainWindow*>(data);
    window->previewCSV();
}

void MainWindow::onProcess(Fl_Widget* w, void* data) {
    auto* window = static_cast<MainWindow*>(data);
    window->processCSV();
}

void MainWindow::onExport(Fl_Widget* w, void* data) {
    auto* window = static_cast<MainWindow*>(data);
    window->exportResults();
}

void MainWindow::chooseCSVFile() {
    Fl_File_Chooser chooser(".", "CSV Files (*.csv)", Fl_File_Chooser::SINGLE, "Choisir un fichier CSV");
    chooser.show();
    while (chooser.shown()) {
        Fl::wait();
    }

    if (chooser.value() && chooser.count() > 0) {
        csv_file_path_ = chooser.value();
        csv_path_input_->value(csv_file_path_.c_str());
        log("Fichier sélectionné: " + csv_file_path_);
    }
}

void MainWindow::previewCSV() {
    if (csv_file_path_.empty()) {
        fl_alert("Veuillez choisir un fichier CSV d'abord.");
        return;
    }

    std::ifstream file(csv_file_path_);
    if (!file.is_open()) {
        log("Erreur: Impossible d'ouvrir le fichier " + csv_file_path_);
        fl_alert("Impossible d'ouvrir le fichier CSV.");
        return;
    }

    std::ostringstream ss;
    ss << file.rdbuf();
    std::string csv_content = ss.str();
    file.close();

    csv_rows_ = CSVParser::parse(csv_content);

    if (csv_rows_.empty()) {
        preview_buffer_->text("Aucune donnée trouvée dans le CSV.");
        log("Aucune donnée trouvée dans le fichier CSV.");
        return;
    }

    std::ostringstream preview;
    preview << "ICCID                 | Device Name\n";
    preview << "----------------------+-----------------------------\n";
    for (size_t i = 0; i < csv_rows_.size() && i < 10; ++i) {
        preview << csv_rows_[i].iccid;
        // Padding
        for (size_t j = csv_rows_[i].iccid.length(); j < 22; ++j) preview << " ";
        preview << "| " << csv_rows_[i].device_name << "\n";
    }
    if (csv_rows_.size() > 10) {
        preview << "... et " << (csv_rows_.size() - 10) << " lignes supplémentaires\n";
    }

    preview_buffer_->text(preview.str().c_str());
    log("Prévisualisation: " + std::to_string(csv_rows_.size()) + " lignes trouvées.");
}

void MainWindow::processCSV() {
    if (csv_rows_.empty()) {
        fl_alert("Veuillez d'abord prévisualiser le fichier CSV.");
        return;
    }

    bool dry_run = dry_run_check_->value();
    auto config = getAPIConfig();

    if (!dry_run && (config.api_token.empty() || config.api_token.length() < 8)) {
        fl_alert("Veuillez entrer une clé API valide.");
        return;
    }

    log("Traitement démarré (" + std::to_string(csv_rows_.size()) + " éléments)...");

    Processor processor(config, dry_run);
    processor.setProgressCallback([this](const std::string& msg) {
        log(msg);
        Fl::check(); // Permet à l'interface de se rafraîchir
    });

    last_results_ = processor.processRows(csv_rows_);
}

void MainWindow::exportResults() {
    if (last_results_.empty()) {
        fl_alert("Aucun résultat à exporter. Veuillez d'abord traiter les SIM.");
        return;
    }

    Fl_File_Chooser chooser(".", "CSV Files (*.csv)", Fl_File_Chooser::CREATE, "Exporter les résultats");
    chooser.preset_file("simbase_results.csv");
    chooser.show();
    while (chooser.shown()) {
        Fl::wait();
    }

    if (!chooser.value()) return;

    std::string output_path = chooser.value();
    if (output_path.substr(output_path.length() - 4) != ".csv") {
        output_path += ".csv";
    }

    // Convertir les résultats en format CSV
    std::vector<std::map<std::string, std::string>> rows;
    for (const auto& result : last_results_) {
        std::map<std::string, std::string> row;
        row["iccid"] = result.iccid;
        row["status"] = result.status;
        row["message"] = result.message;
        row["http_code"] = result.http_code > 0 ? std::to_string(result.http_code) : "";
        rows.push_back(row);
    }

    std::string csv_output = CSVParser::toCSV(rows);

    std::ofstream outfile(output_path);
    if (!outfile.is_open()) {
        fl_alert("Erreur: Impossible de créer le fichier de sortie.");
        log("Erreur: Impossible de créer " + output_path);
        return;
    }

    outfile << csv_output;
    outfile.close();

    log("Résultats exportés vers: " + output_path);
    fl_message("Résultats exportés avec succès vers:\n%s", output_path.c_str());
}

} // namespace simbase
