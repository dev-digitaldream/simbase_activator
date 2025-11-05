#pragma once

#include <FL/Fl_Window.H>
#include <FL/Fl_Input.H>
#include <FL/Fl_Secret_Input.H>
#include <FL/Fl_Choice.H>
#include <FL/Fl_Button.H>
#include <FL/Fl_Text_Display.H>
#include <FL/Fl_Text_Buffer.H>
#include <FL/Fl_Check_Button.H>
#include <FL/Fl_File_Chooser.H>
#include <memory>
#include "../core/processor.h"
#include "../core/csv_parser.h"

namespace simbase {

class MainWindow : public Fl_Window {
public:
    MainWindow(int w, int h, const char* title);
    ~MainWindow();

private:
    // Configuration API
    Fl_Secret_Input* api_token_input_;
    Fl_Input* base_url_input_;
    Fl_Choice* api_version_choice_;
    Fl_Choice* auth_type_choice_;
    Fl_Input* path_template_input_;

    // CSV
    Fl_Button* choose_csv_btn_;
    Fl_Input* csv_path_input_;
    Fl_Check_Button* dry_run_check_;

    // Actions
    Fl_Button* preview_btn_;
    Fl_Button* process_btn_;
    Fl_Button* export_btn_;

    // Log
    Fl_Text_Display* log_display_;
    Fl_Text_Buffer* log_buffer_;

    // Preview
    Fl_Text_Display* preview_display_;
    Fl_Text_Buffer* preview_buffer_;

    // Données
    std::vector<CSVRow> csv_rows_;
    std::vector<ProcessResult> last_results_;
    std::string csv_file_path_;

    // Callbacks
    static void onChooseCSV(Fl_Widget* w, void* data);
    static void onPreview(Fl_Widget* w, void* data);
    static void onProcess(Fl_Widget* w, void* data);
    static void onExport(Fl_Widget* w, void* data);

    void chooseCSVFile();
    void previewCSV();
    void processCSV();
    void exportResults();

    void log(const std::string& message);
    void clearLog();
    APIConfig getAPIConfig() const;
};

} // namespace simbase
