#ifndef UI_HPP
#define UI_HPP

#include <gtkmm.h>
#include <regex>
#include <vector>
#include <string>
#include <map>
#include <sstream>
#include "../logic/ErrorLogic.hpp"
#include "../logic/Interpreter/InterpreterLogic.hpp"
#include "../logic/Interpreter/ControlSyntaxLogic.hpp"
#include "../logic/modules/importConfig.hpp"
#include "../logic/modules/Assembly.h"
#include "../logic/Integration/pythonBridge.hpp"
// #include "../logic/onClick.hpp"

typedef InterpreterLogic::Variables VARIABLE;

class MainWindow : public Gtk::Window
{
public:
    MainWindow()
    {
        set_title("OgYtScriptC++");
        set_default_size(800, 600);

        // main content
        box.set_orientation(Gtk::Orientation::VERTICAL);

        // top content
        top_box.add_css_class("top-container");
        top_box.set_size_request(-1, 40);
        auto top_label = Gtk::make_managed<Gtk::Label>("Toolbar / Menu Area");
        top_box.append(*top_label);
        box.append(top_box);

        run_button.set_label("Run Code");
        run_button.set_margin_start(20);
        run_button.signal_clicked().connect(sigc::mem_fun(*this, &MainWindow::on_run_clicked));
        top_box.append(run_button);

        // center content (left editor)
        mid_box.set_orientation(Gtk::Orientation::HORIZONTAL);
        mid_box.set_expand(true);

        // left content
        left_box.set_orientation(Gtk::Orientation::HORIZONTAL);
        left_box.set_size_request(150, -1);
        left_box.add_css_class("left-container");
        auto left_label = Gtk::make_managed<Gtk::Label>("Project Tree");
        left_box.append(*left_label);
        mid_box.append(left_box);

        // center content (TextView)
        scrolled_window.set_child(txtbox);
        scrolled_window.set_policy(Gtk::PolicyType::AUTOMATIC,
                                   Gtk::PolicyType::AUTOMATIC);
        scrolled_window.add_css_class("text-box-container");
        scrolled_window.set_expand(true);
        mid_box.append(scrolled_window);

        // ハイライトのセットアップ
        buffer = txtbox.get_buffer();
        setup_tags();
        buffer->signal_changed().connect(
            sigc::mem_fun(*this, &MainWindow::on_buffer_changed));

        box.append(mid_box);

        // bottom content
        bottom_box.add_css_class("bottom-container");
        bottom_box.set_size_request(-1, 40);
        console_output.set_text("Console: Ready");
        console_output.set_margin_start(10);
        console_output.set_halign(Gtk::Align::START);
        bottom_box.append(console_output);
        box.append(bottom_box);

        set_child(box);

        // CSS の適用
        apply_css();
    }

private:
    Gtk::Box box;
    Gtk::Box top_box;
    Gtk::Box mid_box;
    Gtk::Box left_box;
    Gtk::Box bottom_box;
    Gtk::TextView txtbox;
    Gtk::ScrolledWindow scrolled_window;
    Glib::RefPtr<Gtk::TextBuffer> buffer;
    Gtk::Button run_button;
    Gtk::Label console_output;

    // Member function declarations
    void setup_tags()
    {
        auto tag_keyword = buffer->create_tag("keyword");
        tag_keyword->property_foreground() = "#569cd6";
        tag_keyword->property_weight() = Pango::Weight::BOLD;

        auto tag_special = buffer->create_tag("special");
        tag_special->property_foreground() = "#4EC9B0";

        auto tag_control = buffer->create_tag("control");
        tag_control->property_foreground() = "#C586C0";

        auto tag_string = buffer->create_tag("string");
        tag_string->property_foreground() = "#ce9178";

        auto tag_comment = buffer->create_tag("comment");
        tag_comment->property_foreground() = "#6a9955";
        tag_comment->property_weight() = Pango::Weight::BOLD;

        auto tag_bracket0 = buffer->create_tag("bracket0");
        tag_bracket0->property_foreground() = "#ffd700";
        tag_bracket0->property_weight() = Pango::Weight::BOLD;

        auto tag_bracket1 = buffer->create_tag("bracket1");
        tag_bracket1->property_foreground() = "#da70d6";
        tag_bracket1->property_weight() = Pango::Weight::BOLD;

        auto tag_bracket2 = buffer->create_tag("bracket2");
        tag_bracket2->property_foreground() = "#179fff";
        tag_bracket2->property_weight() = Pango::Weight::BOLD;

        auto tag_bracket999 = buffer->create_tag("bracket999");
        tag_bracket999->property_foreground() = "#9cdcfe";

        auto tag_function = buffer->create_tag("function");
        tag_function->property_foreground() = "#dcdcaa";

        auto tag_number = buffer->create_tag("number");
        tag_number->property_foreground() = "#b5cea8";

        auto tag_default = buffer->create_tag("default");
        tag_default->property_foreground() = "#ffffff";

        auto x86_64_asm = buffer->create_tag("asmv");
        x86_64_asm->property_foreground() = "#ff00e6";

        auto __f90_math = buffer->create_tag("__f90_math");
        __f90_math->property_foreground() = "#5100ff";

        // エラー背景用のタグ (暗めの赤)
        auto tag_error = buffer->create_tag("error_bg");
        tag_error->property_background() = "#4b1818";
    }

    void on_buffer_changed()
    {
        auto start = buffer->begin();
        auto end = buffer->end();
        buffer->remove_all_tags(start, end);

        Glib::ustring text = buffer->get_text();
        std::string raw_text = text.raw();

        // キーワード (Blue: #569cd6)
        std::regex keyword_re("\\b(int|uint|sint|double|udouble|sdouble|string|Array|float|ufloat|sfloat|long|ulong|slong|long long|ulong long|slong long|short|ushort|sshort|char|noexcept|override|Oclass|sizeof|size_t|public|private|assemble|static|void|NULL|to_String|to_Int|to_double|HKEY_CLASSES_ROOT|HKEY_CURRENT_USER|HKEY_LOCAL_MACHINE|HKEY_USERS|HKEY_CURRENT_CONFIG|DISKPART|CMD|function|const|let|var|SELECT|AS|CURSOR|UNION|TABLE|FILE_GENERIC_READ)\\b");

        // スペシャル (Green: #4ec9b0)
        std::regex special_re("\\b(!|sInp|input|HTML|CSS|JavaScript|SQL|BAT|OGPS_1|BigInt|BigBase|Regex|BIN|OCT|HEX|to_BIN|to_OCT|to_HEX|__Base_num_[3-9]__|__Big__Base_num_[3-9]__|__Base_num_[1-5][0-9]__|__Big__Base_num_[1-5][0-9]__|__Base_num_6[0-2]__|__Big_Base_num_6[0-2]__|exception|showHTML|document|MosqSoundStart|MosqSoundStop|DOREMI|AutoScript|misleep|ssleep|msleep|hsleep|Python)\\b");

        // 制御文 (Purple: #C586C0)
        std::regex control_re("\\b(if|else|elif|endif|EQU|NEQ|AND|OR|NOT|XOR|0A|0V|IA|IV|for|endfor|while|endwhile|do|enddo|switch|endswitch|case|break|continue|default|try|endtry|catch|INFINITY|return|import|KEY_READ|KEY_WRITE|KEY_ALL_ACCESS|def|forEach|Oclass|CLASS|id|ID|bool|true|false)\\b");

        std::regex string_re("(\".*?\")|(\'.*?\')");
        std::regex comment_re("//.*");
        std::regex ternary_op_re("[\\?\\:]"); // 三項演算子の記号 ? と :
        std::regex var_basic_re("\\b(div|span|p|html|head|body|title|table|thead|tbody|tfooter|th|tr|td|button|ol|ul|al|li)\\b");
        // 変数宣言のハイライト (最後の空のパイプ | を削除)
        std::regex var_decl_re("\\b(int|uint|sint|string|bool|double|udouble|sdouble|float|ufloat|sfloat|long long|long|ulong long|slong long|ulong|slong|short|ushort|sshort|char|HTML|CSS|JavaScript|BigInt|Regex|BIN|OCT|HEX|__Base_num_[3-9]__|__Base_num_[1-5][0-9]__|__Base_num_6[0-2]__|AutoScript|SQL|Array)\\s+([a-zA-Z_][a-zA-Z0-9_]*)");
        std::regex class_re("\\b(Oclass|CLASS)\\s+([a-zA-Z_][a-zA-Z0-9_]*)");
        std::regex struct_re("\\b(struct|TABLE)\\s+([a-zA-Z_][a-zA-Z0-9_]*)");
        std::regex func_re("\\b(print|println|c_str)\\b"); // 特定の関数のみハイライトを適用
        std::regex number_re("\\b(0x[0-9a-fA-F]+|\\d+\\.?\\d*)\\b");

        // Math型
        std::regex math_re("\\b(MathSin|MathCos|MathTan|MathASin|MathACos|MathATan|MathSqrt|MathCbrt|MathLog[2-9]|MathLog[1][1-6]|MathPower|MathFact|MathE|MathPI|MathPower[2-5]|MathPermutation|MathCombination|MathIntegralInt|MathIntegral|MathDoubleIntegral|MathTripleIntegral|MathTetraIntegral|MathPentaIntegral|Math[1-4]EQT|MathPhi|MathMobius|MathDiv0|MathDiv1|MathDivS|MathPrime|MathExtGCD|MathBell|MathGamma|MathCatalan|MathECatalan|MathFibonacci|MathLucas|MathAAiry|MathBAiry|MathDwIntegral|MathFreIntegral|MathClausen|MathLerTransc|MathPolyLog|MathHWzeta|MathBarnesInteger|MathBarnesReal|MathDigamma|MathTrigamma|MathPolygamma|MathWeiss|MathJacoSN|MathJacoDN|MathWeissP|MathJacoT1|MathSvd|MathInverseMatrix|MathAverage|SwiftMathAdd|MathStdDeviation|MathMode|MathQuartile|MathCorrelationCoefficient|MathDifferentiate|MathDoubleDifferentiate|MathQuarticEquation|MathNormalDistributionPDF|MathNormalDistributionCDF|MathPoissonDistributionPMF|MathGammaDistribution|MathGammaDistribution|MathChiSquaredDistribution|MathTDistribution|MathFDistribution|MathNewtonMethod|MathDichotomy|MathSimpsonMethod)\\b");

        // windows関連
        std::regex windows_re("\\b(RegCreateKeyExA|RegOpenKeyExA|RegCloseKey|RegDeleteKeyExA|RegSetValueExA|RegQueryValueExA|WinCreateMsgBox|GTKCreateMsgBox|HWGetMemoryInfo|HWGetCPUCoreInfo|PBGetDiskInfo|PBGetLogicalDriveInfo|NetGetIPAddress|GetGlobalMemoryInfo|GetMemoryUsageInfo|GetTotalRAMInfo|GetAvailabelRAMInfo|GetTotalPageFileInfo|GetAvailabelPageFileInfo|GetAvailabelVirtualMemorySizeInfo|GetTotalVirtualMemorySizeInfo|GetAvailabelExtendedVirtualMemorySizeInfo|GetMemoryInformationCode|GetOgYtScriptMemoryUsageInfo|OpenServiceManager|GetServiceInfo|OpenCommand|CreateMsgBox|VolPysDiskMitigationIO|CreateORGetObjectID|CreateUSNJournalData|GetCSVLocalNodeControl|FSCTLDeleteObjectId|FSCTLDeleteUSNJournal|SetCursorPosition|GetCurrentCursorPosition|ExSetCursorPosition|CtrlKeyControl|Command|GetCPUName|GetCerealNumber|GetSystemProductName|GetProductName|GetSystemRoot)\\b");

        // PCData
        std::regex pc_data_re("\\b(GetCPUName|GetCerealNumber|GetSystemProductName|GetProductName|GetSystemRoot|GetProductID|GetDisplayVersion|GetBuildLab|GetBuildLabEx|GetComposEditID|GetCMDTrueTypeFont|GetProductKey|GetOSProdConID|GetOSProductPFN|GetShell|GetLastHeartBeat)\\b");

        // AutoScript関連
        std::regex auto_script_re("\\b(CtrlKeyControl|ShiftKeyControl|WindowsKey|AltKeyControl|EscapeKeyControl|MouseControlSetCursorPositionN|OpenCMD)\\b");

        // NET
        std::regex net_re("\\b(WlanEnumeratorInterfaces|WlanExtractPsdIEDataList|WlanSetPsdIEDataList|WlanGetAvailableNetworkList|WlanGetInterfaceCapability|WlanGetProfile|WlanGetProfileCustomUserData|WlanGetProfileList|WlanGetSecuritySettings|WlanGetSupportedDeviceServices|WlanQueryAutoConfigParameter|WlanReasonCodeToString|BluetoothAuthenticateDevice|BluetoothAuthenticateMultipleDevices|BluetoothDisplayDeviceProperties|BluetoothFindFirstDevice|BluetoothFindFirstRadio|BluetoothFindNextDevice|BluetoothFindNextRadio|BluetoothGetDeviceInfo|BluetoothGetRadioInfo|BluetoothIsConnectable|BluetoothIsDiscoverable|BluetoothIsVersionAvailable|BluetoothSdpEnumAttributes|BluetoothSdpGetAttributeValue|BluetoothSdpGetContainerElementData|BluetoothSdpGetElementData|GetNetworkInterfaces|GetWiFiInterfaces|StartNetwork|StopNetwork|FetchHTTP|GetRequest|LookupAddr|LookupCNAME|CreateServerGo|ServerPathRegisterGo|CreateServerAndMsgGo|ServeFileFSGo|GoDNS|CanonicalHeaderKey|DetectContentType|DetectContentTypeSelect|NewTLSServer|ResponseRecorder|CookieNew|GetHTTPConnectionTrace|WithClientTrace|DumpRequest|DumpRequestOut|DumpResponse|ReverseProxy|NewChunkedReader|NewChunkedWriter|Hijacker|ServerShutdown|ProcessEnv|GetWiFiStats|GetWiFiPacket|StartWiFiCapture|StopWiFiCapture|FindAllDevs|OpenLive|OpenOffline|NewInactiveHandleSetSnaplen|NewInactiveHandleEnabledHandle|NewInactiveHandleNewPacketSource|NewInactiveHandleSetBPFFilter|NewInactiveHandleSetBufferSize|NewInactiveHandleSetimmediateMode|NewInactiveHandleSetPromisc|NewInactiveHandleSetTimeout|ZeroCopyReadPacketData|NewPacketSourceLiveCapture|NewPacketSourceErrorLivecapture|NewPacketSourceDecodeOption|NewPacketSourceDecodeOptionByte|NewPacketSourceDecodeOptionZeroAllocation|NewPacketSourcePacket|PacketSourceNextPacketDetail|PacketSourceNextPacket|PacketNetworkLayerInspect|PacketTransportInspectC|PacketAppInspectApplicationC|PacketDataInspectPacketDataC|PacketNewSerializeBufferBuildUDPPC|HandleWritePacketDataC)\\b");

        // AssemblyNET
        std::regex assembly_net_re("\\b(BuildIPv4HeaderASM)\\b");

        // Security
        std::regex security_re("\\b(GetFileAclRust|FileAccessRightControl)\\b");

        // RPC
        std::regex rpc_re("\\b(RpcNsBuidingExportA|RpcNsBindingExportPnPA|RpcNsBindingExportW|RpcNsBindingImportBeginW)\\b");

        // DesktopControl
        std::regex desk_ctrl_re("\\b(AuxGetDevCapsW|AuxGetNumDevs)\\b");

        // FileControl
        std::regex file_re("\\b(AreFileApisANSI|CompareFileTime|CreateDirectory2W|CreateFileW|DeleteFileW|FileTimeToLocalFileTime|FindChangeNotification|FindFirstFileExW|FindFirstStreamW|FindFirstVolumeW|GetCompressedFileSizeW|GetDiskFreeSpaceExW|GetDiskFreeSpaceW|GetDriveTypeW|GetFileAttributesExW|GetFileAttributesW|GetFileSizeEx|GetFileTime|GetFileType|GetFinalPathNameByHandleW|GetFullPathNameW|Chtimes|CreateTemp|OpenFile|OpenFileAppend|OpenInRoot|ExpandEnv|GetEnv|LookupEnv)\\b");

        // x86-64 Assembly
        std::regex x86_64_asm_code_re("\\b(x86_64MathSin|x86_64WlanGetProfile|ARM64MathIntegralInt|ARM64DoubleMathIntegralIntEx1|ARM64MathDoubleIntegralIntFast|ARM64MathTripleIntegralIntFast|ARM64MathTripleIntegralIntFast|ARM64MathTetraIntegralIntEx|ARM64TetraMathIntegralIntFast|ARM64MathPentaIntegralIntEx|ARM64MathLinearEquation|ARM64Add|ARM64MathFactorial|ARM64MathMobius|ARM64MathGamma|ARM64MathPhi|ARM64MathExtGCD|MathStdDeviation|ARM64MathMove|ARM64MathQuartile|ARM64MathCovariance|ARM64MathCorrelationCoefficient|ARM64MathQuarticEquation|ARM64MathNormalDistributionPDF|ARM64MathNormalDistributionCDF|ARM64MathPoissonDistributionPMF|ARM64MathGammaDistribution|ARM64MathBetaDistribution|ARM64MathChiSquaredDistribution|ARM64MathTDistribution|ARM64MathFDistribution|ARM64MathNewtonMethod|ARM64MathDichotomy|ARM64MathSimpsonsMethod)\\b");

        // fortran 
        std::regex __f90_math_re("\\b(F90MathAdd|F90MathSub|F90MathProduct|F90MathQuotient|F90MathPower|F90MathSin|F90MathCos|F90MathTan|F90MathLinearEquation|F90MathAsin|F90MathAcos|F90MathAtan|F90Math3Power|F90MathSqrt|F90MathExp|F90MathLog|F90MathLog10|F90MathGamma|F90MathAimag|F90MathQuadraticEquation|F90MathCubicEquation|F90MathIntegral|F90MathDoubleIntegral|F90MathSummation|F90MathTripleIntegral|F90MathDifferentiate)\\b");

        /* time関連 & 国コード(3桁)  */
        std::regex time_re("\\b(CurrentTime|CurrentWorldTime)\\b");
        std::regex country_code_re("\\b(MID|NIU|ASM|USA_HL|COK_RAR|PYF|USA_ANC|GMD|USA_LOS|PCN|USA_CAM|USA_CHI|ECW|USA_NEW|EASTER|USA_CAR|BMU|ARG|SGS|CPV|CIV|GBR|ITA|GRC|KEN|RUS_MOS|IRQ|UAE|PAK|BGD|IDN|CHN|JPN|GUM|RUS_SAK|NRU)\\b");

        auto apply_style = [&](const std::regex &re, const std::string &tag_name)
        {
            auto words_begin = std::sregex_iterator(raw_text.begin(), raw_text.end(), re);
            auto words_end = std::sregex_iterator();

            for (std::sregex_iterator i = words_begin; i != words_end; ++i)
            {
                std::smatch match = *i;
                auto m_start = buffer->get_iter_at_offset(match.position());
                auto m_end = buffer->get_iter_at_offset(match.position() + match.length());
                buffer->apply_tag_by_name(tag_name, m_start, m_end);
            }
        };

        apply_style(keyword_re, "keyword");
        apply_style(string_re, "string");
        apply_style(special_re, "special");
        apply_style(control_re, "control");    // 制御文を適用
        apply_style(ternary_op_re, "control"); // 三項演算子の記号をハイライト
        apply_style(func_re, "function");
        apply_style(number_re, "number");
        apply_style(comment_re, "comment");
        apply_style(var_basic_re, "bracket999");
        apply_style(class_re, "special");
        apply_style(struct_re, "keyword");
        apply_style(math_re, "special");
        apply_style(windows_re, "special");
        apply_style(auto_script_re, "special");
        apply_style(time_re, "special");
        apply_style(country_code_re, "keyword");
        apply_style(pc_data_re, "special");
        apply_style(net_re, "special");
        apply_style(x86_64_asm_code_re, "asmv");
        apply_style(rpc_re, "special");
        apply_style(security_re, "special");
        apply_style(desk_ctrl_re, "special");
        apply_style(assembly_net_re, "special");
        apply_style(file_re, "special");
        apply_style(__f90_math_re, "__f90_math");

        // 型の後に続く変数名をハイライト (キャプチャグループ 2 を使用)
        auto decl_begin = std::sregex_iterator(raw_text.begin(), raw_text.end(), var_decl_re);
        auto decl_end = std::sregex_iterator();
        for (std::sregex_iterator i = decl_begin; i != decl_end; ++i)
        {
            std::smatch match = *i;
            auto m_start = buffer->get_iter_at_offset(match.position(2));
            auto m_end = buffer->get_iter_at_offset(match.position(2) + match.length(2));
            buffer->apply_tag_by_name("bracket999", m_start, m_end);
        }

        int depth = 0;
        std::vector<std::string> active_bracket_tags; // 開きかっこで使ったタグを保持するスタック

        for (auto it = buffer->begin(); it != buffer->end(); ++it)
        {
            gunichar c = *it;
            if (!it.get_tags().empty())
                continue;

            if (c == '{' || c == '[' || c == '(')
            {
                std::string tag_name;
                if (c == '(')
                {
                    // 直前の単語を確認してif, for, while なら紫色、それ以外なら黄色にする
                    auto check_it = it;

                    // 空白を読み飛ばす
                    while (check_it != buffer->begin())
                    {
                        auto prev = check_it;
                        --prev;

                        if (g_unichar_isspace(*prev))
                        {
                            check_it = prev;
                        }
                        else
                        {
                            break;
                        }
                    }

                    // 単語の開始位置を探す
                    auto word_end = check_it;
                    auto word_start = check_it;

                    while (word_start != buffer->begin())
                    {
                        auto prev = word_start;
                        --prev;

                        if (g_unichar_isalnum(*prev) || *prev == '_')
                        {
                            word_start = prev;
                        }
                        else
                        {
                            break;
                        }
                    }

                    Glib::ustring word = buffer->get_text(word_start, word_end);
                    tag_name = (word == "if" ||
                                word == "for" ||
                                word == "while")
                                   ? "control"
                                   : "bracket0";
                }
                else
                {
                    // {} や [] は既存のレインボーロジックを適用
                    tag_name = "bracket" + std::to_string(depth % 3);
                }

                auto next_it = it;
                ++next_it;
                buffer->apply_tag_by_name(tag_name, it, next_it);
                active_bracket_tags.push_back(tag_name); // 使ったタグをスタックに保存
                depth++;
            }
            else if (c == '}' || c == ']' || c == ')')
            {
                depth = std::max(0, depth - 1);
                std::string tag_name = "bracket0"; // default
                if (!active_bracket_tags.empty())
                {
                    tag_name = active_bracket_tags.back(); // 開いた時と同じ色を取得
                    active_bracket_tags.pop_back();
                }
                auto next_it = it;
                ++next_it;
                buffer->apply_tag_by_name(tag_name, it, next_it);
            }
            else
            {
                // ブラケット以外の文字かつ、他のタグ（キーワード等）が適用されていない場合に白い文字を適用
                auto next_it = it;
                ++next_it;
                buffer->apply_tag_by_name("default", it, next_it);
            }
        }
    }

    void on_run_clicked()
    {
        std::string code = buffer->get_text();
        std::stringstream ss(code);
        std::string line;
        InterpreterLogic::Variables variables;
        auto &vars = variables.int_vars;
        auto &uint_vars = variables.uint_vars;
        auto &sint_vars = variables.sint_vars;
        auto &ulong_vars = variables.ulong_vars;
        auto &slong_vars = variables.slong_vars;
        auto &ulong_long_vars = variables.ulong_long_vars;
        auto &slong_long_vars = variables.slong_long_vars;
        auto &ushort_vars = variables.ushort_vars;
        auto &sshort_vars = variables.sshort_vars;
        auto &str_vars = variables.string_vars;
        auto &double_vars = variables.double_vars;
        auto &float_vars = variables.float_vars;
        auto &short_vars = variables.short_vars;
        auto &bool_vars = variables.bool_vars;
        auto &long_vars = variables.long_vars;
        auto &long_long_vars = variables.long_long_vars;
        ArrayVariables::Store array_store;
        std::string resultText = "";
        int lineCount = 0;
        bool array_imported = false;
        bool programmer_imported = false;
        bool mosquito_sound_imported = false;
        bool windows_api_imported = false;
        bool vector_imported = false;
        bool algorithm_imported = false;
        bool math_imported = false;
        bool system_imported = false;
        bool time_imported = false;
        bool auto_script_imported = false;
        bool thread_imported = false;
        bool python_imported = false;
        bool pc_data_imported = false;
        bool net_imported = false;
        bool rpc_imported = false;
        bool asm_imported = false;
        bool file_imported = false;
        std::map<std::string, std::string> auto_scripts;

        ErrorLogic::clear_highlights(buffer);

        while (std::getline(ss, line))
        {
            lineCount++;

            // 行全体のトリミングとコメント除去
            size_t start = line.find_first_not_of(" \t\r\n");
            if (start == std::string::npos)
                continue;

            line = line.substr(start);

            // 行内コメント (//) を除去
            size_t comment_pos = line.find("//");
            if (comment_pos != std::string::npos)
            {
                line = line.substr(0, comment_pos);
            }

            if (line.empty() || line.substr(0, 2) == "//")
            {
                continue;
            }
            line.erase(line.find_last_not_of(" \t\r\n") + 1);

            if (line.find("import") == 0)
            {
                if (line.find("\"Array\"") != std::string::npos)
                {
                    array_imported = true;
                }
                else if (line.find("\"programmer\"") != std::string::npos)
                {
                    programmer_imported = true;
                }
                else if (line.find("\"Mosquito\"") != std::string::npos)
                {
                    mosquito_sound_imported = true;
                }
                else if (line.find("\"windows\"") != std::string::npos)
                {
                    windows_api_imported = true;
                }
                else if (line.find("\"vector\"") != std::string::npos)
                {
                    vector_imported = true;
                }
                else if (line.find("\"algorithm\"") != std::string::npos)
                {
                    algorithm_imported = true;
                }
                else if (line.find("\"math\"") != std::string::npos)
                {
                    math_imported = true;
                }
                else if (line.find("\"System\"") != std::string::npos)
                {
                    system_imported = true;
                }
                else if (line.find("\"time\"") != std::string::npos)
                {
                    time_imported = true;
                }
                else if (line.find("\"AutoScript\"") != std::string::npos)
                {
                    auto_script_imported = true;
                }
                else if (line.find("\"thread\"") != std::string::npos)
                {
                    thread_imported = true;
                }
                else if (line.find("\"python\"") != std::string::npos)
                {
                    python_imported = true;
                }
                else if (line.find("\"PCData\"") != std::string::npos)
                {
                    pc_data_imported = true;
                }
                else if (line.find("\"NET\"") != std::string::npos)
                {
                    net_imported = true;
                }
                else if (line.find("\"RPC\"") != std::string::npos)
                {
                    rpc_imported = true;
                }
                else if (line.find("\"Assembly\"") != std::string::npos)
                {
                    asm_imported = true;
                }
                else if (line.find("\"file\"") != std::string::npos)
                {
                    file_imported = true;
                }
                continue;
            }
            else if (line.find("AutoScript") == 0)
            {
                if (!auto_script_imported)
                {
                    resultText += ErrorLogic::build_msg(lineCount, "AutoScript import is required.", true);
                    ErrorLogic::highlight_line(buffer, lineCount);
                    break;
                }

                static const std::regex auto_script_re(
                    R"(^AutoScript\s+([a-zA-Z_][a-zA-Z0-9_]*)\s*=\s*\(\s*$)");
                std::smatch auto_script_match;

                if (!std::regex_match(line, auto_script_match, auto_script_re))
                {
                    resultText += ErrorLogic::build_msg(lineCount, "Invalid AutoScript declaration.", true);
                    ErrorLogic::highlight_line(buffer, lineCount);
                    break;
                }

                const std::string script_name = auto_script_match[1].str();
                std::string script_body;
                std::string body_line;
                bool closed = false;

                while (std::getline(ss, body_line))
                {
                    lineCount++;

                    const size_t body_start =
                        body_line.find_first_not_of(" \t\r\n");
                    if (body_start == std::string::npos)
                    {
                        continue;
                    }

                    body_line = body_line.substr(body_start);
                    const size_t body_end =
                        body_line.find_last_not_of(" \t\r\n");
                    body_line.erase(body_end + 1);

                    if (body_line == ");")
                    {
                        closed = true;
                        break;
                    }

                    if (body_line.rfind("int", 0) == 0)
                    {
                        if (!InterpreterLogic::INT::handle_int_decl(
                                body_line, vars, lineCount, resultText, buffer,
                                windows_api_imported))
                        {
                            break;
                        }
                    }
                    else if (body_line.rfind("print", 0) == 0)
                    {
                        if (!InterpreterLogic::PRINT::handle_print(
                                body_line, vars, str_vars, double_vars,
                                float_vars, long_long_vars, ulong_long_vars,
                                slong_long_vars, long_vars, ulong_vars,
                                slong_vars, uint_vars, sint_vars, short_vars,
                                ushort_vars, sshort_vars, bool_vars, lineCount,
                                resultText, buffer, auto_script_imported))
                        {
                            break;
                        }
                    }
                    else if (body_line.rfind("MouseControlSetCursorPositionN", 0) == 0)
                    {
                        OgYtAutomaticControlBatchScripts::MouseControl::handle_mouse_control_set_cursor_position_n(
                            body_line, lineCount, resultText, buffer, auto_script_imported);
                    }
                    else if (body_line.rfind("MouseControlLeftOnClick", 0) == 0)
                    {
                        OgYtAutomaticControlBatchScripts::MouseControl::handle_mouse_control_left_on_click(
                            body_line, lineCount, resultText, buffer, auto_script_imported);
                    }
                    else if (body_line.rfind("MouseControlLeftDoubleClick", 0) == 0)
                    {
                        OgYtAutomaticControlBatchScripts::MouseControl::handle_mouse_control_left_double_click(
                            body_line, lineCount, resultText, buffer, auto_script_imported);
                    }
                    else if (body_line.rfind("MouseControlRightOnClick", 0) == 0)
                    {
                        OgYtAutomaticControlBatchScripts::MouseControl::handle_mouse_control_right_on_click(
                            body_line, lineCount, resultText, buffer, auto_script_imported);
                    }
                    else if (body_line.rfind("MouseControlRightDoubleClick", 0) == 0)
                    {
                        OgYtAutomaticControlBatchScripts::MouseControl::handle_mouse_control_right_double_click(
                            body_line, lineCount, resultText, buffer, auto_script_imported);
                    }
                    else if (body_line.rfind("ShowCursor", 0) == 0)
                    {
                        OgYtAutomaticControlBatchScripts::MouseControl::handle_mouse_control_show_cursor(
                            body_line, lineCount, resultText, buffer, auto_script_imported);
                    }
                    else if (body_line.rfind("GetCursorAddressHandle", 0) == 0)
                    {
                        OgYtAutomaticControlBatchScripts::MouseControl::handle_get_cursor_address_handle(
                            body_line, lineCount, resultText, buffer, auto_script_imported);
                    }
                    else if (body_line.rfind("SetPhysicalCursorPosition", 0) == 0)
                    {
                        OgYtAutomaticControlBatchScripts::MouseControl::handle_set_physical_cursor_position(
                            body_line, lineCount, resultText, buffer, auto_script_imported);
                    }
                    else if (body_line.rfind("SetMousePointerSpeed", 0) == 0)
                    {
                        OgYtAutomaticControlBatchScripts::MouseControl::handle_set_mouse_pointer_speed(
                            body_line, lineCount, resultText, buffer, auto_script_imported);
                    }
                    else if (body_line.rfind("ResetMousePointerSpeed", 0) == 0)
                    {
                        OgYtAutomaticControlBatchScripts::MouseControl::handle_reset_mouse_pointer_speed(
                            body_line, lineCount, resultText, buffer, auto_script_imported);
                    }
                    else if (body_line.rfind("CtrlKeyControl", 0) == 0)
                    {
                        OgYtAutomaticControlBatchScripts::KeyBoardControl::Ctrl::handle_ctrl_key_control(
                            body_line, lineCount, resultText, buffer, auto_script_imported);
                    }
                    else if (body_line.rfind("ShiftKeyControl", 0) == 0)
                    {
                        OgYtAutomaticControlBatchScripts::KeyBoardControl::Shift::handle_shift_key_control(
                            body_line, lineCount, resultText, buffer, auto_script_imported);
                    }
                    else if (body_line.rfind("CtrlShiftKeyControl", 0) == 0)
                    {
                        OgYtAutomaticControlBatchScripts::KeyBoardControl::Ctrl_Shift::handle_ctrl_shift_key_control(
                            body_line, lineCount, resultText, buffer, auto_script_imported);
                    }
                    else if (body_line.rfind("WindowsKeyControl", 0) == 0)
                    {
                        OgYtAutomaticControlBatchScripts::KeyBoardControl::Windows::handle_windows_key_control(
                            body_line, lineCount, resultText, buffer, auto_script_imported);
                    }
                    else if (body_line.rfind("CtrlWindowsKeyControl", 0) == 0)
                    {
                        OgYtAutomaticControlBatchScripts::KeyBoardControl::Ctrl_Windows::handle_ctrl_windows_key_control(
                            body_line, lineCount, resultText, buffer, auto_script_imported);
                    }
                    else if (body_line.rfind("CtrlShiftWindowsKeyControl", 0) == 0)
                    {
                        OgYtAutomaticControlBatchScripts::KeyBoardControl::Ctrl_Shift_Windows::handle_ctrl_shift_windows_key_control(
                            body_line, lineCount, resultText, buffer, auto_script_imported);
                    }
                    else if (body_line.rfind("AltKeyControl", 0) == 0)
                    {
                        OgYtAutomaticControlBatchScripts::KeyBoardControl::Alt::handle_alt_key_control(
                            body_line, lineCount, resultText, buffer, auto_script_imported);
                    }
                    else if (body_line.rfind("ShiftAltKeyControl", 0) == 0)
                    {
                        OgYtAutomaticControlBatchScripts::KeyBoardControl::Shift_Alt::handle_shift_alt_key_control(
                            body_line, lineCount, resultText, buffer, auto_script_imported);
                    }
                    else if (body_line.rfind("CtrlAltKeyControl", 0) == 0)
                    {
                        OgYtAutomaticControlBatchScripts::KeyBoardControl::Ctrl_Alt::handle_ctrl_alt_key_control(
                            body_line, lineCount, resultText, buffer, auto_script_imported);
                    }
                    else if (body_line.rfind("EscapeKeyControl", 0) == 0)
                    {
                        OgYtAutomaticControlBatchScripts::KeyBoardControl::Escape::handle_escape_key_control(
                            body_line, lineCount, resultText, buffer, auto_script_imported);
                    }
                    else if (body_line.rfind("AltTabKeyControl", 0) == 0)
                    {
                        OgYtAutomaticControlBatchScripts::KeyBoardControl::AltTab::handle_alt_tab_key_control(
                            body_line, lineCount, resultText, buffer, auto_script_imported);
                    }
                    else if (body_line.rfind("ShiftCapsLockKeyControl", 0) == 0)
                    {
                        OgYtAutomaticControlBatchScripts::KeyBoardControl::Shift_CapsLock::handle_shift_caps_lock_key_control(
                            body_line, lineCount, resultText, buffer, auto_script_imported);
                    }
                    else if (body_line.rfind("TabKeyControl", 0) == 0)
                    {
                        OgYtAutomaticControlBatchScripts::KeyBoardControl::Tab::handle_tab_key_control(
                            body_line, lineCount, resultText, buffer, auto_script_imported);
                    }
                    else if (body_line.rfind("CapsLockKeyControl", 0) == 0)
                    {
                        OgYtAutomaticControlBatchScripts::KeyBoardControl::CapsLock::handle_caps_lock_key_control(
                            body_line, lineCount, resultText, buffer, auto_script_imported);
                    }
                    else if (body_line.rfind("InsertKeyControl", 0) == 0)
                    {
                        OgYtAutomaticControlBatchScripts::KeyBoardControl::Insert::handle_insert_key_control(
                            body_line, lineCount, resultText, buffer, auto_script_imported);
                    }
                    else if (body_line.rfind("OpenCMD", 0) == 0)
                    {
                        OgYtAutomaticControlBatchScripts::CommandControl::handle_open_cmd(
                            body_line, lineCount, resultText, buffer, auto_script_imported);
                    }
                    else
                    {
                        resultText += ErrorLogic::build_msg(
                            lineCount,
                            "Unknown AutoScript command '" + body_line + "'",
                            true);
                        ErrorLogic::highlight_line(buffer, lineCount);
                        break;
                    }

                    script_body += body_line + "\n";
                }

                if (!closed)
                {
                    resultText += ErrorLogic::build_msg(
                        lineCount, "Expected ');' to close AutoScript.", true);
                    ErrorLogic::highlight_line(buffer, lineCount);
                    break;
                }

                auto_scripts[script_name] = script_body;
            }
            else if (line.find("Assembly") == 0)
            {
                if (!asm_imported)
                {
                    ImportError::is_assembly_imported(
                        lineCount, resultText, buffer, asm_imported, "Assembly");
                    break;
                }

                static const std::regex assembly_re(R"(^Assembly\s*\(\s*$)");

                if (!std::regex_match(line, assembly_re))
                {
                    resultText += ErrorLogic::build_msg(
                        lineCount, "Invalid Assembly block. Expected 'Assembly ('", true);
                    ErrorLogic::highlight_line(buffer, lineCount);
                    break;
                }

                std::string body_line;
                bool closed = false;
                bool failed = false;

                while (std::getline(ss, body_line))
                {
                    lineCount++;

                    const size_t body_start =
                        body_line.find_first_not_of(" \t\r\n");
                    if (body_start == std::string::npos)
                    {
                        continue;
                    }

                    body_line = body_line.substr(body_start);
                    const size_t body_end =
                        body_line.find_last_not_of(" \t\r\n");
                    body_line.erase(body_end + 1);

                    if (body_line == ");")
                    {
                        closed = true;
                        break;
                    }

                    if (body_line.rfind("//", 0) == 0)
                    {
                        continue;
                    }

                    if (!AssemblyControl::handle_asm_print(
                            body_line, lineCount, resultText, buffer, asm_imported))
                    {
                        failed = true;
                        break;
                    }
                }

                if (failed)
                {
                    break;
                }

                if (!closed)
                {
                    resultText += ErrorLogic::build_msg(
                        lineCount, "Expected ');' to close Assembly block.", true);
                    ErrorLogic::highlight_line(buffer, lineCount);
                    break;
                }
            }
            else if (line.find("Python") == 0)
            {
                if (!python_imported)
                {
                    resultText += ErrorLogic::build_msg(lineCount, "Python import is required.", true);
                    ErrorLogic::highlight_line(buffer, lineCount);
                    break;
                }

                static const std::regex python_re(
                    R"(^Python\s+([a-zA-Z_][a-zA-Z0-9_]*)\s*=\s*\(\s*$)");
                std::smatch python_match;

                if (!std::regex_match(line, python_match, python_re))
                {
                    resultText += ErrorLogic::build_msg(lineCount, "Invalid Python declaration.", true);
                    ErrorLogic::highlight_line(buffer, lineCount);
                    break;
                }

                const std::string script_name = python_match[1].str();
                std::string script_body;
                std::string body_line;
                bool closed = false;

                while (std::getline(ss, body_line))
                {
                    lineCount++;

                    const size_t body_start =
                        body_line.find_first_not_of(" \t\r\n");
                    if (body_start == std::string::npos)
                    {
                        continue;
                    }

                    body_line = body_line.substr(body_start);
                    const size_t body_end =
                        body_line.find_last_not_of(" \t\r\n");
                    body_line.erase(body_end + 1);

                    if (body_line == ");")
                    {
                        closed = true;
                        break;
                    }
                    else if (body_line.rfind("print", 0) == 0)
                    {
                        //
                    }
                    else
                    {
                        resultText += ErrorLogic::build_msg(
                            lineCount,
                            "Unknown Python command '" + body_line + "'",
                            true);
                        ErrorLogic::highlight_line(buffer, lineCount);
                        break;
                    }

                    script_body += body_line + "\n";
                }

                if (!closed)
                {
                    resultText += ErrorLogic::build_msg(
                        lineCount, "Expected ');' to close Python.", true);
                    ErrorLogic::highlight_line(buffer, lineCount);
                    break;
                }

                auto_scripts[script_name] = script_body;
            }
            else if (line.rfind("if", 0) == 0)
            {
                if (!ControlSyntaxLogic::IF::handle_if_statement(line, ss, vars, double_vars, float_vars, long_vars, ulong_vars, slong_vars, long_long_vars, ulong_long_vars, slong_long_vars, uint_vars, sint_vars, short_vars, ushort_vars, sshort_vars, str_vars, bool_vars, lineCount, resultText, buffer))
                {
                    break; // エラーが発生した場合は実行を停止
                }
                // handle_if_statement が複数行を処理するので、ループの先頭に戻る
                continue;
            }
            else if (line.rfind("for", 0) == 0)
            {
                /*
                if (!ControlSyntaxLogic::FOR::handle_for_statement(
                        line, ss, vars, double_vars, float_vars, long_vars, ulong_vars, slong_vars,
                        long_long_vars, ulong_long_vars, slong_long_vars, uint_vars, sint_vars,
                        short_vars, ushort_vars, sshort_vars, str_vars, bool_vars,
                        lineCount, resultText, buffer))
                {
                    break;
                }
                continue;
                */
            }
            else if (line.rfind("while", 0) == 0)
            {
                //
            }

            /* x86-64 Assembly */
            else if (line.find("x86_64MathSin") != std::string::npos)
            {
                if (!Math::handle_x86_64_sin(line, double_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }

            else if (line.find("int") == 0)
            {
                if (!InterpreterLogic::INT::handle_int_decl(line, vars, lineCount, resultText, buffer, windows_api_imported))
                {
                    break;
                }
            }
            else if (line.find("uint") == 0)
            {
                if (!InterpreterLogic::UNSIGNED_INT::handle_unsigned_int(line, uint_vars, vars, double_vars, long_long_vars, lineCount, resultText, buffer))
                {
                    break;
                }
            }
            else if (line.find("sint") == 0)
            {
                if (!InterpreterLogic::SIGNED_INT::handle_signed_int(line, uint_vars, sint_vars, vars, double_vars, long_long_vars, lineCount, resultText, buffer))
                {
                    break;
                }
            }
            else if (line.find("long") == 0)
            {
                if (!InterpreterLogic::LONG__::handle_long(line, long_vars, vars, lineCount, resultText, buffer))
                {
                    break;
                }
            }
            else if (line.find("ulong") == 0)
            {
                if (!InterpreterLogic::UNSIGNED_LONG::handle_unsigned_long(line, ulong_vars, vars, double_vars, long_long_vars, lineCount, resultText, buffer))
                {
                    break;
                }
            }
            else if (line.find("slong") == 0)
            {
                if (!InterpreterLogic::SIGNED_LONG::handle_signed_long(line, slong_vars, vars, lineCount, resultText, buffer))
                {
                    break;
                }
            }
            else if (line.find("long long") == 0)
            {
                if (!InterpreterLogic::LONG_LONG::handle_long_long_decl(line, long_long_vars, vars, lineCount, resultText, buffer))
                {
                    break;
                }
            }
            else if (line.find("ulong long") == 0)
            {
                if (!InterpreterLogic::UNSIGNED_LONG_LONG::handle_unsigned_long_long(line, ulong_long_vars, vars, lineCount, resultText, buffer))
                {
                    break;
                }
            }
            else if (line.find("slong long") == 0)
            {
                if (!InterpreterLogic::SIGNED_LONG_LONG::handle_signed_long_long(line, slong_long_vars, vars, lineCount, resultText, buffer))
                {
                    break;
                }
            }
            else if (line.find("short") == 0)
            {
                if (!InterpreterLogic::SHORT::handle_short(line, short_vars, vars, double_vars, long_long_vars, lineCount, resultText, buffer))
                {
                    break;
                }
            }
            else if (line.find("ushort") == 0)
            {
                if (!InterpreterLogic::UNSIGNED_SHORT::handle_unsigned_short(line, ushort_vars, uint_vars, sint_vars, vars, double_vars, long_long_vars, lineCount, resultText, buffer))
                {
                    break;
                }
            }
            else if (line.find("sshort") == 0)
            {
                if (!InterpreterLogic::SIGNED_SHORT::handle_signed_short(line, sshort_vars, sint_vars, vars, double_vars, long_long_vars, lineCount, resultText, buffer))
                {
                    break;
                }
            }
            else if (line.find("float") == 0)
            {
                if (!InterpreterLogic::FLOAT::handle_float(line, float_vars, lineCount, resultText, buffer, windows_api_imported))
                {
                    break;
                }
            }
            else if (line.find("bool") == 0)
            {
                if (!InterpreterLogic::BOOL::handle_bool_decl(line, bool_vars, lineCount, resultText, buffer))
                {
                    break;
                }
            }

            else if (line.find("Array") == 0)
            {
                if (line.find("MathInverseMatrix") != std::string::npos)
                {
                    if (!Math::handle_math_inverse_matrix(
                            line, double_vars, vars, array_store, lineCount,
                            resultText, buffer, math_imported, array_imported))
                    {
                        break;
                    }
                }
                else if (!Array::handle_type_array(
                             line, array_store, lineCount, resultText, buffer,
                             array_imported))
                {
                    break;
                }
            }

            /**
             *
             * @brief 数学ライブラリ
             *
             */
            else if (line.find("F90MathPower") != std::string::npos)
            {
                if (!Math::Fortran::handle_f90_math_power(line, double_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("F90MathSin") != std::string::npos)
            {
                if (!Math::Fortran::handle_f90_math_sin(line, double_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("F90MathCos") != std::string::npos)
            {
                if (!Math::Fortran::handle_f90_math_cos(line, double_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("F90MathTan") != std::string::npos)
            {
                if (!Math::Fortran::handle_f90_math_tan(line, double_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("F90MathAsin") != std::string::npos)
            {
                if (!Math::Fortran::handle_f90_math_asin(line, double_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("F90MathLinearEquation") != std::string::npos)
            {
                if (!Math::Fortran::handle_f90_math_linear_equation(line, double_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("F90MathQuadraticEquation") != std::string::npos)
            {
                if (!Math::Fortran::handle_f90_math_quadratic_equation(line, double_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("F90MathCubicEquation") != std::string::npos)
            {
                if (!Math::Fortran::handle_f90_math_cubic_equation(line, double_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("F90MathAcos") != std::string::npos)
            {
                if (!Math::Fortran::handle_f90_math_acos(line, double_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("F90MathAtan") != std::string::npos)
            {
                if (!Math::Fortran::handle_f90_math_atan(line, double_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("F90Math3Power") != std::string::npos)
            {
                if (!Math::Fortran::handle_f90_math_3power(line, double_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("F90MathSqrt") != std::string::npos)
            {
                if (!Math::Fortran::handle_f90_math_sqrt(line, double_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("F90MathExp") != std::string::npos)
            {
                if (!Math::Fortran::handle_f90_math_exp(line, double_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("F90MathLog") != std::string::npos)
            {
                if (!Math::Fortran::handle_f90_math_log(line, double_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("F90MathLog10") != std::string::npos)
            {
                if (!Math::Fortran::handle_f90_math_log10(line, double_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("F90MathGamma") != std::string::npos)
            {
                if (!Math::Fortran::handle_f90_math_gamma(line, double_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("F90MathAimag") != std::string::npos)
            {
                if (!Math::Fortran::handle_f90_math_aimag(line, double_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("F90MathIntegral") != std::string::npos)
            {
                if (!Math::Fortran::handle_f90_math_integral(line, double_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("F90MathDoubleIntegral") != std::string::npos)
            {
                if (!Math::Fortran::handle_f90_math_double_integral(line, double_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("F90MathTripleIntegral") != std::string::npos)
            {
                if (!Math::Fortran::handle_f90_math_triple_integral(line, double_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("F90MathSummation") != std::string::npos)
            {
                if (!Math::Fortran::handle_f90_math_summation(line, double_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("F90MathDifferentiate") != std::string::npos)
            {
                if (!Math::Fortran::handle_f90_math_differentiate(line, double_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("MathSin") != std::string::npos)
            {
                if (!Math::handle_sin(line, double_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("MathCos") != std::string::npos)
            {
                if (!Math::handle_cos(line, double_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("MathTan") != std::string::npos)
            {
                if (!Math::handle_tan(line, double_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("MathASin") != std::string::npos)
            {
                if (!Math::handle_asin(line, double_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("MathACos") != std::string::npos)
            {
                if (!Math::handle_acos(line, double_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("MathATan") != std::string::npos)
            {
                if (!Math::handle_atan(line, double_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("MathPI") != std::string::npos)
            {
                if (!Math::handle_PI(line, double_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("MathLog2") != std::string::npos)
            {
                if (!Math::handle_log2(line, double_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("MathLog3") != std::string::npos)
            {
                if (!Math::handle_log3(line, double_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("MathLog4") != std::string::npos)
            {
                if (!Math::handle_log4(line, double_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("MathSqrt") != std::string::npos)
            {
                if (!Math::handle_sqrt(line, double_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("MathCbrt") != std::string::npos)
            {
                if (!Math::handle_cbrt(line, double_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("MathPentaIntegral") != std::string::npos)
            {
                if (!Math::handle_5Penta_Integral(line, double_vars, long_long_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("MathTetraIntegral") != std::string::npos)
            {
                if (!Math::handle_4Tetra_Integral(line, double_vars, long_long_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("MathTripleIntegral") != std::string::npos)
            {
                if (!Math::handle_3Triple_Integral(line, double_vars, long_long_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("MathDoubleIntegral") != std::string::npos)
            {
                if (!Math::handle_2Double_Integral(line, double_vars, long_long_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("ARM64MathIntegralInt") != std::string::npos)
            {
                if (!Math::Assembly::Integral::handle_math_integral_int(line, double_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("ARM64DoubleMathIntegralIntEx1") != std::string::npos)
            {
                if (!Math::Assembly::Integral::handle_double_integral_int_ex1(line, double_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("ARM64MathDoubleIntegralIntFast") != std::string::npos)
            {
                if (!Math::Assembly::Integral::handle_double_integral_int_fast(line, double_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("ARM64MathTripleIntegralIntFast") != std::string::npos)
            {
                if (!Math::Assembly::Integral::handle_triple_integral_int_ex1(line, double_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("ARM64MathTripleIntegralIntFast") != std::string::npos)
            {
                if (!Math::Assembly::Integral::handle_math_triple_integral_int_fast(line, double_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("ARM64MathTetraIntegralIntEx") != std::string::npos)
            {
                if (!Math::Assembly::Integral::handle_tetra_integral_int_ex(line, double_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("ARM64TetraMathIntegralIntFast") != std::string::npos)
            {
                if (!Math::Assembly::Integral::handle_tetra_integral_int_fast(line, double_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("ARM64MathPentaIntegralIntEx") != std::string::npos)
            {
                if (!Math::Assembly::Integral::handle_penta_integral_int_ex1(line, double_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("ARM64MathLinearEquation") != std::string::npos)
            {
                if (!Math::Assembly::Integral::handle_arm64_linear_equation(line, double_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("ARM64Add") != std::string::npos)
            {
                if (!Math::Assembly::handle_arm64_math_add(line, double_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("ARM64MathFactorial") != std::string::npos)
            {
                if (!Math::Assembly::handle_arm64_math_factorial(line, double_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("ARM64MathMobius") != std::string::npos)
            {
                if (!Math::Assembly::handle_arm64_math_mobius(line, double_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("ARM64MathGamma") != std::string::npos)
            {
                if (!Math::Assembly::handle_arm64_math_gamma(line, double_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("ARM64MathPhi") != std::string::npos)
            {
                if (!Math::Assembly::handle_arm64_math_phi(line, double_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("ARM64MathExtGCD") != std::string::npos)
            {
                if (!Math::Assembly::handle_arm64_math_ext_gcd(line, double_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("ARM64MathMove") != std::string::npos)
            {
                if (!Math::Assembly::handle_arm64_math_move(line, double_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("ARM64MathQuartile") != std::string::npos)
            {
                if (!Math::Assembly::handle_arm64_math_quartile(line, double_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("ARM64MathCovariance") != std::string::npos)
            {
                if (!Math::Assembly::handle_arm64_math_covariance(line, double_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("ARM64MathCorrelationCoefficient") != std::string::npos)
            {
                if (!Math::Assembly::handle_arm64_math_correlation_coefficient(line, double_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("ARM64MathQuarticEquation") != std::string::npos)
            {
                if (!Math::Assembly::handle_arm64_math_quartic_equation(line, double_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("ARM64MathNormalDistributionPDF") != std::string::npos)
            {
                if (!Math::Assembly::handle_arm64_math_normal_distribution_pdf(line, double_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("ARM64MathNormalDistributionCDF") != std::string::npos)
            {
                if (!Math::Assembly::handle_arm64_math_normal_distribution_cdf(line, double_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("ARM64MathPoissonDistributionPMF") != std::string::npos)
            {
                if (!Math::Assembly::handle_arm64_math_poisson_distribution_pmf(line, double_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("ARM64MathGammaDistribution") != std::string::npos)
            {
                if (!Math::Assembly::handle_arm64_math_gamma_distribution(line, double_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("ARM64MathBetaDistribution") != std::string::npos)
            {
                if (!Math::Assembly::handle_arm64_math_beta_distribution(line, double_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("ARM64MathChiSquaredDistribution") != std::string::npos)
            {
                if (!Math::Assembly::handle_arm64_math_chi_squared_distribution(line, double_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("ARM64MathTDistribution") != std::string::npos)
            {
                if (!Math::Assembly::handle_arm64_math_t_distribution(line, double_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("ARM64MathFDistribution") != std::string::npos)
            {
                if (!Math::Assembly::handle_arm64_math_f_distribution(line, double_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("ARM64MathNewtonMethod") != std::string::npos)
            {
                if (!Math::Assembly::handle_arm64_math_newton_method(line, double_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("ARM64MathDichotomy") != std::string::npos)
            {
                if (!Math::Assembly::handle_arm64_math_dichotomy(line, double_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("ARM64MathSimpsonsMethod") != std::string::npos)
            {
                if (!Math::Assembly::handle_arm64_math_simpsons_method(line, double_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("MathQuartile") != std::string::npos)
            {
                if (!Math::handle_math_quartile(line, double_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("MathDifferentiate") != std::string::npos)
            {
                if (!Math::handle_math_differentiate(line, double_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("MathDoubleDifferentiate") != std::string::npos)
            {
                if (!Math::handle_math_double_differentiate(line, double_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("MathQuarticEquation") != std::string::npos)
            {
                if (!Math::handle_math_quartic_equation(line, double_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("MathStdDeviation") != std::string::npos)
            {
                if (!Math::Assembly::handle_arm64_math_std_deviation(line, double_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("MathStdDeviation") != std::string::npos)
            {
                if (!Math::handle_standard_deviation(line, double_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("MathIntegral") != std::string::npos)
            {
                if (!Math::handle_1integral(line, double_vars, long_long_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("MathPower5") != std::string::npos)
            {
                if (!Math::handle_5power(line, double_vars, long_long_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("MathPower4") != std::string::npos)
            {
                if (!Math::handle_4power(line, double_vars, long_long_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("MathPower3") != std::string::npos)
            {
                if (!Math::handle_3power(line, double_vars, long_long_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("MathPower2") != std::string::npos)
            {
                if (!Math::handle_2power(line, double_vars, long_long_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("MathPower") != std::string::npos)
            {
                if (!Math::handle_power(line, double_vars, long_long_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("MathFact") != std::string::npos)
            {
                if (!Math::handle_fact(line, double_vars, long_long_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("MathPermutation") != std::string::npos)
            {
                if (!Math::handle_permutation(line, double_vars, long_long_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("MathCombination") != std::string::npos)
            {
                if (!Math::handle_combination(line, double_vars, long_long_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("Math1EQT") != std::string::npos)
            {
                if (!Math::handle_1_equation(line, double_vars, long_long_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("Math2EQT") != std::string::npos)
            {
                if (!Math::handle_2_equation(line, double_vars, long_long_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("Math3EQT") != std::string::npos)
            {
                if (!Math::handle_3_equation(line, double_vars, long_long_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("MathPhi") != std::string::npos)
            {
                if (!Math::handle_phi(line, double_vars, sint_vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("MathMobius") != std::string::npos)
            {
                if (!Math::handle_mobius(line, double_vars, sint_vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("MathDiv0") != std::string::npos)
            {
                if (!Math::handle_divisor_0(line, double_vars, sint_vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("MathDiv1") != std::string::npos)
            {
                if (!Math::handle_divisor_1(line, double_vars, long_long_vars, sint_vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("MathPrime") != std::string::npos)
            {
                if (!Math::handle_prime(line, double_vars, sint_vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("MathExtGCD") != std::string::npos)
            {
                if (!Math::handle_extGCD(line, double_vars, sint_vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("MathBell") != std::string::npos)
            {
                if (!Math::handle_bell(line, double_vars, sint_vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("MathGamma") != std::string::npos)
            {
                if (!Math::handle_gamma(line, double_vars, sint_vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("MathCatalan") != std::string::npos)
            {
                if (!Math::handle_catalan(line, double_vars, sint_vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("MathECatalan") != std::string::npos)
            {
                if (!Math::handle_Ecatalan(line, double_vars, sint_vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("MathFibonacci") != std::string::npos)
            {
                if (!Math::handle_fibonacci(line, double_vars, sint_vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("MathLucas") != std::string::npos)
            {
                if (!Math::handle_lucas(line, double_vars, sint_vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("MathAAiry") != std::string::npos)
            {
                if (!Math::handle_Aairy(line, double_vars, sint_vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("MathBAiry") != std::string::npos)
            {
                if (!Math::handle_Bairy(line, double_vars, sint_vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("MathDwIntegral") != std::string::npos)
            {
                if (!Math::handle_dw_integral(line, double_vars, sint_vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("MathFreIntegral") != std::string::npos)
            {
                if (!Math::handle_fre_integral(line, double_vars, sint_vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("MathClausen") != std::string::npos)
            {
                if (!Math::handle_clausen(line, double_vars, sint_vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("MathLerTransc") != std::string::npos)
            {
                if (!Math::handle_ler_transc(line, double_vars, sint_vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("MathPolyLog") != std::string::npos)
            {
                if (!Math::handle_poly_log(line, double_vars, long_long_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("MathHWzeta") != std::string::npos)
            {
                if (!Math::handle_hwzeta(line, double_vars, long_long_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("MathBarnesInteger") != std::string::npos)
            {
                if (!Math::handle_barnes_integer(line, double_vars, long_long_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("MathBarnesReal") != std::string::npos)
            {
                if (!Math::handle_barnes_real(line, double_vars, long_long_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("MathDigamma") != std::string::npos)
            {
                if (!Math::handle_di_gamma(line, double_vars, long_long_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("MathTrigamma") != std::string::npos)
            {
                if (!Math::handle_tri_gamma(line, double_vars, long_long_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("MathPolygamma") != std::string::npos)
            {
                if (!Math::handle_poly_gamma(line, double_vars, long_long_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("MathJacoSN") != std::string::npos)
            {
                if (!Math::handle_jacosn(line, double_vars, long_long_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("MathJacoCN") != std::string::npos)
            {
                if (!Math::handle_jacocn(line, double_vars, long_long_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("MathWeiss") != std::string::npos)
            {
                if (!Math::handle_weiss(line, double_vars, long_long_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("MathWeissP") != std::string::npos)
            {
                if (!Math::handle_weiss_P(line, double_vars, long_long_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("MathJacoT1") != std::string::npos)
            {
                if (!Math::handle_jaco_T1(line, double_vars, long_long_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("ARM64MathSvd") != std::string::npos)
            {
                if (!Math::handle_math_svd(line, double_vars, long_long_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("MathAverage") != std::string::npos)
            {
                if (!Math::handle_math_average(line, double_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("MathMode") != std::string::npos)
            {
                if (!Math::handle_mode(line, double_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("MathConvariance") != std::string::npos)
            {
                if (!Math::handle_math_covariance(line, double_vars, vars, array_store, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("MathCorrelationCoefficient") != std::string::npos)
            {
                if (!Math::handle_math_correlation_coefficient(line, double_vars, vars, array_store, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("MathNormalDistributionPDF") != std::string::npos)
            {
                if (!Math::handle_normal_distribution_pdf(line, double_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("MathNormalDistributionCDF") != std::string::npos)
            {
                if (!Math::handle_normal_distribution_cdf(line, double_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("MathPoissonDistributionPMF") != std::string::npos)
            {
                if (!Math::handle_math_poisson_distribution_pmf(line, double_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("MathGammaDistribution") != std::string::npos)
            {
                if (!Math::handle_math_gamma_distribution(line, double_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("MathGammaDistribution") != std::string::npos)
            {
                if (!Math::handle_math_beta_distribution(line, double_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("MathChiSquaredDistribution") != std::string::npos)
            {
                if (!Math::handle_math_chi_squared_distribution(line, double_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("MathTDistribution") != std::string::npos)
            {
                if (!Math::handle_math_t_distribution(line, double_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("MathFDistribution") != std::string::npos)
            {
                if (!Math::handle_math_f_distribution(line, double_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("MathNewtonMethod") != std::string::npos)
            {
                if (!Math::handle_math_newton_method(line, double_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("MathDichotomy") != std::string::npos)
            {
                if (!Math::handle_math_dichotomy(line, double_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("MathSimpsonMethod") != std::string::npos)
            {
                if (!Math::handle_math_simpson_method(line, double_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }

            /**
             * 
             * @brief Fortran Math
             * 
             */
            else if (line.find("F90MathAdd") != std::string::npos)
            {
                if (!Math::Fortran::handle_f90_math_add(line, double_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("F90MathSub") != std::string::npos)
            {
                if (!Math::Fortran::handle_f90_math_sub(line, double_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("F90MathProduct") != std::string::npos)
            {
                if (!Math::Fortran::handle_f90_math_product(line, double_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("F90MathQuotient") != std::string::npos)
            {
                if (!Math::Fortran::handle_f90_math_quotient(line, double_vars, vars, lineCount, resultText, buffer, math_imported))
                {
                    break;
                }
            }
            else if (line.find("double") == 0)
            {
                if (!InterpreterLogic::DOUBLE::handle_double(line, double_vars, vars, lineCount, resultText, buffer))
                {
                    break;
                }
            }
            else if (line.find("BIN") == 0)
            {
                if (!Programmer::handle_BIN_decl(line, vars, str_vars, lineCount, resultText, buffer, programmer_imported))
                {
                    break;
                }
            }
            else if (line.find("__Base_num_") == 0)
            {
                if (!Programmer::handle_any_base_decl(line, vars, str_vars, lineCount, resultText, buffer, programmer_imported))
                {
                    break;
                }
            }
            else if (line.find("OCT") == 0)
            {
                if (!Programmer::handle_OCT_decl(line, vars, str_vars, lineCount, resultText, buffer, programmer_imported))
                {
                    break;
                }
            }
            else if (line.find("HEX") == 0)
            {
                if (!Programmer::handle_HEX_decl(line, vars, str_vars, lineCount, resultText, buffer, programmer_imported))
                {
                    break;
                }
            }
            else if (line.find("MosqSoundStart") == 0)
            {
                if (!MosquitoSound::handle_MosqSoundStart(line, lineCount, resultText, buffer, mosquito_sound_imported))
                {
                    break;
                }
            }
            else if (line.find("MosqSoundStop") == 0)
            {
                if (!MosquitoSound::handle_MosqSoundStop(line, lineCount, resultText, buffer, mosquito_sound_imported))
                {
                    break;
                }
            }
            else if (line.find("DOREMI") == 0)
            {
                if (!MosquitoSound::handle_DoReMiFaSoRaShiDo(line, lineCount, resultText, buffer, mosquito_sound_imported))
                {
                    break;
                }
            }
            else if (line.find("RegOpenKeyExA") == 0)
            {
                if (!RegistryControls::handle_regeditKeyOpen(line, lineCount, resultText, buffer, windows_api_imported))
                {
                    break;
                }
            }
            else if (line.find("RegCreateKeyExA") == 0)
            {
                if (!RegistryControls::handle_regeditKeyCreate(line, lineCount, resultText, buffer, windows_api_imported))
                {
                    break;
                }
            }
            else if (line.find("RegDeleteKeyExA") == 0)
            {
                if (!RegistryControls::handle_regeditKeyDelete(line, lineCount, resultText, buffer, windows_api_imported))
                {
                    break;
                }
            }
            else if (line.find("RegCloseKey") == 0)
            {
                if (!RegistryControls::handle_regeditKeyClose(line, lineCount, resultText, buffer, windows_api_imported))
                {
                    break;
                }
            }
            else if (line.find("RegSetValueExA") == 0)
            {
                if (!RegistryControls::handle_regeditSetValue(line, lineCount, resultText, buffer, windows_api_imported))
                {
                    break;
                }
            }
            else if (line.find("RegQueryValueExA") == 0)
            {
                if (!RegistryControls::handle_regeditQueryValue(line, lineCount, resultText, buffer, windows_api_imported))
                {
                    break;
                }
            }
            else if (line.find("HWGetMemoryInfo") == 0)
            {
                if (!HardWareControls::handle_get_memory_information(line, lineCount, resultText, buffer, windows_api_imported))
                {
                    break;
                }
            }
            else if (line.find("HWGetCPUCoreInfo") == 0)
            {
                if (!HardWareControls::handle_CPU_core_information(line, lineCount, resultText, buffer, windows_api_imported))
                {
                    break;
                }
            }
            else if (line.find("PBGetDiskInfo") == 0)
            {
                if (!PhysicalBoradControls::handle_disk_information(line, lineCount, resultText, buffer, windows_api_imported))
                {
                    break;
                }
            }
            else if (line.find("PBGetLogicalDriveInfo") == 0)
            {
                if (!PhysicalBoradControls::handle_logical_drive_information(line, lineCount, resultText, buffer, windows_api_imported))
                {
                    break;
                }
            }
            else if (line.find("GetGlobalMemoryInfo") == 0)
            {
                if (!RAMControls::handle_get_global_memory_info(line, lineCount, resultText, buffer, windows_api_imported))
                {
                    break;
                }
            }
            else if (line.find("GetMemoryUsageInfo") == 0)
            {
                if (!RAMControls::handle_get_memory_usage_info(line, lineCount, resultText, buffer, windows_api_imported))
                {
                    break;
                }
            }
            else if (line.find("GetTotalRAMInfo") == 0)
            {
                if (!RAMControls::handle_get_total_ram_info(line, lineCount, resultText, buffer, windows_api_imported))
                {
                    break;
                }
            }
            else if (line.find("GetAvailabelRAMInfo") == 0)
            {
                if (!RAMControls::handle_get_availabel_ram_info(line, lineCount, resultText, buffer, windows_api_imported))
                {
                    break;
                }
            }
            else if (line.find("GetTotalPageFileInfo") == 0)
            {
                if (!RAMControls::handle_get_total_page_file_info(line, lineCount, resultText, buffer, windows_api_imported))
                {
                    break;
                }
            }
            else if (line.find("GetAvailabelPageFileInfo") == 0)
            {
                if (!RAMControls::handle_get_total_page_file_info(line, lineCount, resultText, buffer, windows_api_imported))
                {
                    break;
                }
            }
            else if (line.find("GetAvailabelVirtualMemorySizeInfo") == 0)
            {
                if (!RAMControls::handle_get_availabel_virtual_memory_size_info(line, lineCount, resultText, buffer, windows_api_imported))
                {
                    break;
                }
            }
            else if (line.find("GetTotalVirtualMemorySizeInfo") == 0)
            {
                if (!RAMControls::handle_get_total_virtual_memory_size_info(line, lineCount, resultText, buffer, windows_api_imported))
                {
                    break;
                }
            }
            else if (line.find("GetAvailabelExtendedVirtualMemorySizeInfo") == 0)
            {
                if (!RAMControls::handle_get_availabel_extended_virtual_memory_size_info(line, lineCount, resultText, buffer, windows_api_imported))
                {
                    break;
                }
            }
            else if (line.find("GetOgYtScriptMemoryUsageInfo") == 0)
            {
                if (!RAMControls::handle_MyLang_memory_usage(line, lineCount, resultText, buffer, windows_api_imported))
                {
                    break;
                }
            }
            else if (line.find("CurrentWorldTime") == 0)
            {
                if (!Clock::CurrentTime::handle_current_world_time(line, lineCount, resultText, buffer, time_imported))
                {
                    break;
                }
            }
            else if (line.find("OpenServiceManager") == 0)
            {
                if (!ServiceControl::handle_open_service_manager(line, lineCount, resultText, buffer, windows_api_imported))
                {
                    break;
                }
            }
            else if (line.find("GetServiceInfo") == 0)
            {
                if (!ServiceControl::handle_get_service_info(line, lineCount, resultText, buffer, windows_api_imported))
                {
                    break;
                }
            }
            else if (line.find("OpenCommand") == 0)
            {
                if (!System::handle_open_cmd_box(line, lineCount, resultText, buffer, windows_api_imported))
                {
                    break;
                }
            }
            else if (line.find("CreateMsgBox") == 0)
            {
                if (!CreateMsgBox::handle_create_msg_box(line, lineCount, resultText, buffer, windows_api_imported))
                {
                    break;
                }
            }
            else if (line.find("VolPysDiskMitigationIO") == 0)
            {
                if (!IOCTL::handle_volume_physical_disk_mitigation_io(line, lineCount, resultText, buffer, windows_api_imported))
                {
                    break;
                }
            }
            else if (line.find("CreateORGetObjectID") == 0)
            {
                if (!IOCTL::handle_create_or_get_object_id(line, lineCount, resultText, buffer, windows_api_imported))
                {
                    break;
                }
            }
            else if (line.find("CreateUSNJournalData") == 0)
            {
                if (!IOCTL::handle_create_usn_journal_data(line, lineCount, resultText, buffer, windows_api_imported))
                {
                    break;
                }
            }
            else if (line.find("GetCSVLocalNodeControl") == 0)
            {
                if (!IOCTL::handle_fsctl_csv_query_down_level_file_system_characteristics(line, lineCount, resultText, buffer, windows_api_imported))
                {
                    break;
                }
            }
            else if (line.find("FSCTLDeleteObjectId") == 0)
            {
                if (!IOCTL::handle_fsctl_delete_object_id(line, lineCount, resultText, buffer, windows_api_imported))
                {
                    break;
                }
            }
            else if (line.find("FSCTLDeleteReparsePoint") == 0)
            {
                if (!IOCTL::handle_fsctl_delete_reparse_point(line, lineCount, resultText, buffer, windows_api_imported))
                {
                    break;
                }
            }
            else if (line.find("FSCTLDeleteUSNJournal") == 0)
            {
                if (!IOCTL::handle_fsctl_delete_usn_journal(line, lineCount, resultText, buffer, windows_api_imported))
                {
                    break;
                }
            }
            else if (line.find("SetCursorPosition") == 0)
            {
                if (!MouseControl::handle_set_cursor_position(line, lineCount, resultText, buffer, windows_api_imported))
                {
                    break;
                }
            }
            else if (line.find("GetCurrentCursorPosition") == 0)
            {
                if (!MouseControl::handle_get_current_cursor_position(line, lineCount, resultText, buffer, windows_api_imported))
                {
                    break;
                }
            }
            else if (line.find("ExSetCursorPosition") == 0)
            {
                if (!MouseControl::handle_set_cursor_position_ex(line, lineCount, resultText, buffer, windows_api_imported))
                {
                    break;
                }
            }
            else if (line.find("GetFileAclRust") == 0)
            {
                if (!SecurityControl::Rust::handle_get_file_acl_rust(line, lineCount, resultText, buffer, windows_api_imported))
                {
                    break;
                }
            }
            else if (line.find("FileAccessRightControl") == 0)
            {
                if (!SecurityControl::Rust::handle_file_access_right_control(line, lineCount, resultText, buffer, windows_api_imported))
                {
                    break;
                }
            }
            else if (line.find("GetSecurityDescriptor") == 0)
            {
                if (!SecurityControl::Get::handle_get_security_descriptor(line, lineCount, resultText, buffer, windows_api_imported))
                {
                    break;
                }
            }
            else if (line.find("GetSecurityDescriptControl") == 0)
            {
                if (!SecurityControl::Get::handle_get_security_descriptor_control(line, lineCount, resultText, buffer, windows_api_imported))
                {
                    break;
                }
            }

            /* PCData */
            else if (line.find("GetCPUName") == 0)
            {
                if (!msInfo32Control::CPU::handle_get_cpu_name(line, lineCount, resultText, buffer, pc_data_imported))
                {
                    break;
                }
            }
            else if (line.find("GetCerealNumber") == 0)
            {
                if (!msInfo32Control::Numbers::handle_get_cereal_number(line, lineCount, resultText, buffer, pc_data_imported))
                {
                    break;
                }
            }
            else if (line.find("GetSystemProductName") == 0)
            {
                if (!msInfo32Control::Numbers::handle_get_system_product_name(line, lineCount, resultText, buffer, pc_data_imported))
                {
                    break;
                }
            }
            else if (line.find("GetProductName") == 0)
            {
                if (!msInfo32Control::Numbers::handle_get_product_name(line, lineCount, resultText, buffer, pc_data_imported))
                {
                    break;
                }
            }
            else if (line.find("GetSystemRoot") == 0)
            {
                if (!msInfo32Control::Numbers::handle_get_system_root(line, lineCount, resultText, buffer, pc_data_imported))
                {
                    break;
                }
            }
            else if (line.find("GetProductID") == 0)
            {
                if (!msInfo32Control::Numbers::handle_get_prodcuct_id(line, lineCount, resultText, buffer, pc_data_imported))
                {
                    break;
                }
            }
            else if (line.find("GetDisplayVersion") == 0)
            {
                if (!msInfo32Control::Numbers::handle_get_display_version(line, lineCount, resultText, buffer, pc_data_imported))
                {
                    break;
                }
            }
            else if (line.find("GetBuildLab") == 0)
            {
                if (!msInfo32Control::Build::handle_get_build_lab(line, lineCount, resultText, buffer, pc_data_imported))
                {
                    break;
                }
            }
            else if (line.find("GetBuildLabEx") == 0)
            {
                if (!msInfo32Control::Build::handle_get_build_lab_ex(line, lineCount, resultText, buffer, pc_data_imported))
                {
                    break;
                }
            }
            else if (line.find("GetComposEditID") == 0)
            {
                if (!msInfo32Control::Numbers::handle_get_compos_edit_id(line, lineCount, resultText, buffer, pc_data_imported))
                {
                    break;
                }
            }
            else if (line.find("GetCMDTrueTypeFont") == 0)
            {
                if (!msInfo32Control::Application::handle_cmd_true_type_font(line, lineCount, resultText, buffer, pc_data_imported))
                {
                    break;
                }
            }
            else if (line.find("GetProductKey") == 0)
            {
                if (!msInfo32Control::Numbers::handle_get_product_key(line, lineCount, resultText, buffer, pc_data_imported))
                {
                    break;
                }
            }
            else if (line.find("GetOSProdConID") == 0)
            {
                if (!msInfo32Control::Numbers::handle_os_product_content_id(line, lineCount, resultText, buffer, pc_data_imported))
                {
                    break;
                }
            }
            else if (line.find("GetOSProductPFN") == 0)
            {
                if (!msInfo32Control::Numbers::handle_get_os_product_pfn(line, lineCount, resultText, buffer, pc_data_imported))
                {
                    break;
                }
            }
            else if (line.find("GetShell") == 0)
            {
                if (!msInfo32Control::Build::handle_get_shell(line, lineCount, resultText, buffer, pc_data_imported))
                {
                    break;
                }
            }
            else if (line.find("GetLastHeartBeat") == 0)
            {
                if (!msInfo32Control::Build::handle_get_last_heart_beat(line, lineCount, resultText, buffer, pc_data_imported))
                {
                    break;
                }
            }
            /* END PCData */

            else if (line.find("Command") == 0)
            {
                if (!System::handle_executing_command(line, lineCount, resultText, buffer, windows_api_imported))
                {
                    break;
                }
            }
            else if (line.find("string") == 0)
            {
                if (!InterpreterLogic::STRING::handle_string_decl(line, str_vars, lineCount, resultText, buffer))
                {
                    break;
                }
            }
            else if (line.find("print") == 0)
            {
                if (!Array::try_print(line, array_store, resultText) &&
                    !InterpreterLogic::PRINT::handle_print(line, vars, str_vars, double_vars, float_vars, long_long_vars, ulong_long_vars, slong_long_vars, long_vars, ulong_vars, slong_vars, uint_vars, sint_vars, short_vars, ushort_vars, sshort_vars, bool_vars, lineCount, resultText, buffer, windows_api_imported))
                {
                    break;
                }
            }

            /**
             *
             *
             *
             * @brief auto script controller
             *
             *
             *
             */
            else if (line.find("CtrlKeyControl") == 0)
            {
                if (!OgYtAutomaticControlBatchScripts::KeyBoardControl::Ctrl::handle_ctrl_key_control(line, lineCount, resultText, buffer, auto_script_imported))
                {
                    break;
                }
            }
            else if (line.find("MouseControlSetCursorPositionN") == 0)
            {
                if (!OgYtAutomaticControlBatchScripts::MouseControl::handle_mouse_control_set_cursor_position_n(line, lineCount, resultText, buffer, auto_script_imported))
                {
                    break;
                }
            }

            /**
             *
             * @brief security functions
             *
             */
            // else if (line.find("") == 0){}

            /* NET */
            else if (line.find("WlanEnumeratorInterfaces") == 0)
            {
                if (!NetWorkControl::handle_wlan_enumerator_interfaces(line, lineCount, resultText, buffer, net_imported))
                {
                    break;
                }
            }
            else if (line.find("WlanExtractPsdIEDataList") == 0)
            {
                if (!NetWorkControl::handle_wlan_extract_psd_ied_data_list(line, lineCount, resultText, buffer, net_imported))
                {
                    break;
                }
            }
            else if (line.find("WlanSetPsdIEDataList") == 0)
            {
                if (!NetWorkControl::handle_wlan_set_psd_ie_data_list(line, lineCount, resultText, buffer, net_imported))
                {
                    break;
                }
            }
            else if (line.find("WlanGetAvailableNetworkList") == 0)
            {
                if (!NetWorkControl::handle_wlan_get_available_net_work_list(line, lineCount, resultText, buffer, net_imported))
                {
                    break;
                }
            }
            else if (line.find("WlanGetProfileCustomUserData") == 0)
            {
                if (!NetWorkControl::handle_wlan_get_profile_custom_user_data(line, lineCount, resultText, buffer, net_imported))
                {
                    break;
                }
            }
            else if (line.find("WlanGetProfileList") == 0)
            {
                if (!NetWorkControl::handle_wlan_get_profile_list(line, lineCount, resultText, buffer, net_imported))
                {
                    break;
                }
            }
            else if (line.find("WlanGetProfile") == 0)
            {
                if (!NetWorkControl::handle_wlan_get_profile(line, lineCount, resultText, buffer, net_imported))
                {
                    break;
                }
            }
            else if (line.find("WlanGetSecuritySettings") == 0)
            {
                if (!NetWorkControl::handle_wlan_get_security_settings(line, lineCount, resultText, buffer, net_imported))
                {
                    break;
                }
            }
            else if (line.find("WlanGetSupportedDeviceServices") == 0)
            {
                if (!NetWorkControl::handle_wlan_get_supported_device_services(line, lineCount, resultText, buffer, net_imported))
                {
                    break;
                }
            }
            else if (line.find("WlanQueryAutoConfigParameter") == 0)
            {
                if (!NetWorkControl::handle_wlan_query_auto_config_parameter(line, lineCount, resultText, buffer, net_imported))
                {
                    break;
                }
            }
            else if (line.find("WlanReasonCodeToString") == 0)
            {
                if (!NetWorkControl::handle_wlan_reason_code_to_string(line, lineCount, resultText, buffer, net_imported))
                {
                    break;
                }
            }

            else if (line.find("BluetoothAuthenticateDevice") == 0)
            {
                if (!BluetoothControl::handle_bluetooth_authenticate_device(line, lineCount, resultText, buffer, net_imported))
                {
                    break;
                }
            }
            else if (line.find("BluetoothAuthenticateMultipleDevices") == 0)
            {
                if (!BluetoothControl::handle_bluetooth_authenticate_multiple_devices(line, lineCount, resultText, buffer, net_imported))
                {
                    break;
                }
            }
            else if (line.find("BluetoothDisplayDeviceProperties") == 0)
            {
                if (!BluetoothControl::handle_bluetooth_display_device_properties(line, lineCount, resultText, buffer, net_imported))
                {
                    break;
                }
            }
            else if (line.find("BluetoothFindFirstDevice") == 0)
            {
                if (!BluetoothControl::handle_bluetooth_find_first_device(line, lineCount, resultText, buffer, net_imported))
                {
                    break;
                }
            }
            else if (line.find("BluetoothFindFirstRadio") == 0)
            {
                if (!BluetoothControl::handle_bluetooth_find_first_radio(line, lineCount, resultText, buffer, net_imported))
                {
                    break;
                }
            }
            else if (line.find("BluetoothFindNextDevice") == 0)
            {
                if (!BluetoothControl::handle_bluetooth_find_next_device(line, lineCount, resultText, buffer, net_imported))
                {
                    break;
                }
            }
            else if (line.find("BluetoothFindNextRadio") == 0)
            {
                if (!BluetoothControl::handle_bluetooth_find_next_radio(line, lineCount, resultText, buffer, net_imported))
                {
                    break;
                }
            }
            else if (line.find("BluetoothGetDeviceInfo") == 0)
            {
                if (!BluetoothControl::handle_bluetooth_get_device_info(line, lineCount, resultText, buffer, net_imported))
                {
                    break;
                }
            }
            else if (line.find("BluetoothGetRadioInfo") == 0)
            {
                if (!BluetoothControl::handle_bluetooth_get_radio_info(line, lineCount, resultText, buffer, net_imported))
                {
                    break;
                }
            }
            else if (line.find("BluetoothIsConnectable") == 0)
            {
                if (!BluetoothControl::handle_bluetooth_is_connectable(line, lineCount, resultText, buffer, net_imported))
                {
                    break;
                }
            }
            else if (line.find("BluetoothIsDiscoverable") == 0)
            {
                if (!BluetoothControl::handle_bluetooth_is_discoverable(line, lineCount, resultText, buffer, net_imported))
                {
                    break;
                }
            }
            else if (line.find("BluetoothIsVersionAvailable") == 0)
            {
                if (!BluetoothControl::handle_bluetooth_is_version_available(line, lineCount, resultText, buffer, net_imported))
                {
                    break;
                }
            }
            else if (line.find("BluetoothSdpEnumAttributes") == 0)
            {
                if (!BluetoothControl::handle_bluetooth_sdp_enum_attributes(line, lineCount, resultText, buffer, net_imported))
                {
                    break;
                }
            }
            else if (line.find("BluetoothSdpGetAttributeValue") == 0)
            {
                if (!BluetoothControl::handle_bluetooth_sdp_get_attribute_value(line, lineCount, resultText, buffer, net_imported))
                {
                    break;
                }
            }
            else if (line.find("BluetoothSdpGetContainerElementData") == 0)
            {
                if (!BluetoothControl::handle_bluetooth_sdp_get_container_element_data(line, lineCount, resultText, buffer, net_imported))
                {
                    break;
                }
            }
            else if (line.find("BluetoothSdpGetElementData") == 0)
            {
                if (!BluetoothControl::handle_bluetooth_sdp_get_element_data(line, lineCount, resultText, buffer, net_imported))
                {
                    break;
                }
            }
            else if (line.find("GetNetworkInterfaces") == 0)
            {
                if (!NetWorkControl::Go::handle_get_network_interfaces(line, lineCount, resultText, buffer, net_imported))
                {
                    break;
                }
            }
            else if (line.find("GetWiFiInterfaces") == 0)
            {
                if (!NetWorkControl::Go::handle_get_wifi_interfaces(line, lineCount, resultText, buffer, net_imported))
                {
                    break;
                }
            }
            else if (line.find("GetWiFiStats") == 0)
            {
                if (!NetWorkControl::Go::WiFiControl::handle_get_wifi_stats(line, lineCount, resultText, buffer, net_imported))
                {
                    break;
                }
            }
            else if (line.find("StartNetwork") == 0)
            {
                if (!NetWorkControl::Go::handle_start_net_work(line, lineCount, resultText, buffer, net_imported))
                {
                    break;
                }
            }
            else if (line.find("StopNetwork") == 0)
            {
                if (!NetWorkControl::Go::handle_stop_net_work(line, lineCount, resultText, buffer, net_imported))
                {
                    break;
                }
            }
            else if (line.find("FetchHTTP") == 0)
            {
                if (!NetWorkControl::Go::handle_fetch_http(line, lineCount, resultText, buffer, net_imported))
                {
                    break;
                }
            }
            else if (line.find("GetRequest") == 0)
            {
                if (!NetWorkControl::Go::handle_get_request(line, lineCount, resultText, buffer, net_imported, str_vars))
                {
                    break;
                }
            }
            else if (line.find("LookupAddr") == 0)
            {
                if (!NetWorkControl::Go::handle_lookup_addr(line, lineCount, resultText, buffer, net_imported))
                {
                    break;
                }
            }
            else if (line.find("LookupCNAME") == 0)
            {
                if (!NetWorkControl::Go::handle_lookup_cname(line, lineCount, resultText, buffer, net_imported))
                {
                    break;
                }
            }
            else if (line.find("CreateServerGo") == 0)
            {
                if (!NetWorkControl::Go::ServerControl::handle_create_server_go(line, lineCount, resultText, buffer, net_imported))
                {
                    break;
                }
            }
            else if (line.find("ServerPathRegisterGo") == 0)
            {
                if (!NetWorkControl::Go::ServerControl::handle_server_path_register_go(line, lineCount, resultText, buffer, net_imported, str_vars))
                {
                    break;
                }
            }
            else if (line.find("CreateServerAndMsgGo") == 0)
            {
                if (!NetWorkControl::Go::ServerControl::handle_create_server_and_msg_go(line, lineCount, resultText, buffer, net_imported, str_vars))
                {
                    break;
                }
            }
            else if (line.find("ServeFileFSGo") == 0)
            {
                if (!NetWorkControl::Go::ServerControl::handle_serve_file_fs(line, lineCount, resultText, buffer, net_imported, str_vars))
                {
                    break;
                }
            }
            else if (line.find("GoDNS") == 0)
            {
                if (!NetWorkControl::Go::ServerControl::handle_go_dns(line, lineCount, resultText, buffer, net_imported, str_vars))
                {
                    break;
                }
            }
            else if (line.find("CanonicalHeaderKey") == 0)
            {
                if (!NetWorkControl::Go::ServerControl::handle_canonical_header_key(line, lineCount, resultText, buffer, net_imported, str_vars))
                {
                    break;
                }
            }
            else if (line.find("DetectContentTypeSelect") == 0)
            {
                if (!NetWorkControl::Go::ServerControl::handle_detect_content_type_select(
                        line, lineCount, resultText, buffer, net_imported, str_vars, vars))
                {
                    break;
                }
            }
            else if (line.find("DetectContentType") == 0)
            {
                if (!NetWorkControl::Go::ServerControl::handle_detect_content_type(line, lineCount, resultText, buffer, net_imported))
                {
                    break;
                }
            }
            else if (line.find("NewTLSServer") == 0)
            {
                if (!NetWorkControl::Go::Test::handle_new_tls_server(line, lineCount, resultText, buffer, net_imported, str_vars))
                {
                    break;
                }
            }
            else if (line.find("ResponseRecorder") == 0)
            {
                if (!NetWorkControl::Go::Test::handle_response_recorder(line, lineCount, resultText, buffer, net_imported, str_vars))
                {
                    break;
                }
            }
            else if (line.find("CookieNew") == 0)
            {
                if (!NetWorkControl::Go::Cookie::handle_cookie_new(line, lineCount, resultText, buffer, net_imported, str_vars))
                {
                    break;
                }
            }
            else if (line.find("GetHTTPConnectionTrace") == 0)
            {
                if (!NetWorkControl::Go::HTTPTrace::handle_get_http_connection_trace(line, lineCount, resultText, buffer, net_imported, str_vars))
                {
                    break;
                }
            }
            else if (line.find("WithClientTrace") == 0)
            {
                if (!NetWorkControl::Go::HTTPTrace::handle_with_client_trace(line, lineCount, resultText, buffer, net_imported, str_vars))
                {
                    break;
                }
            }
            else if (line.find("DumpRequest") == 0)
            {
                if (!NetWorkControl::Go::HTTPUtility::handle_dump_request(line, lineCount, resultText, buffer, net_imported, str_vars))
                {
                    break;
                }
            }
            else if (line.find("DumpRequestOut") == 0)
            {
                if (!NetWorkControl::Go::HTTPUtility::handle_dump_request_out(line, lineCount, resultText, buffer, net_imported, str_vars))
                {
                    break;
                }
            }
            else if (line.find("DumpResponse") == 0)
            {
                if (!NetWorkControl::Go::HTTPUtility::handle_dump_response(line, lineCount, resultText, buffer, net_imported))
                {
                    break;
                }
            }
            else if (line.find("ReverseProxy") == 0)
            {
                if (!NetWorkControl::Go::HTTPUtility::handle_reverse_proxy(line, lineCount, resultText, buffer, net_imported))
                {
                    break;
                }
            }
            else if (line.find("NewChunkedReader") == 0)
            {
                if (!NetWorkControl::Go::HTTPUtility::handle_new_chunked_reader(line, lineCount, resultText, buffer, net_imported))
                {
                    break;
                }
            }
            else if (line.find("NewChunkedWriter") == 0)
            {
                if (!NetWorkControl::Go::HTTPUtility::handle_new_chunked_writer(line, lineCount, resultText, buffer, net_imported, str_vars))
                {
                    break;
                }
            }
            else if (line.find("Hijacker") == 0)
            {
                if (!NetWorkControl::Go::ServerControl::handle_hijacker(line, lineCount, resultText, buffer, net_imported, str_vars))
                {
                    break;
                }
            }
            else if (line.find("ServerShutdown") == 0)
            {
                if (!NetWorkControl::Go::ServerControl::handle_server_shutdown(line, lineCount, resultText, buffer, net_imported))
                {
                    break;
                }
            }
            else if (line.find("ProcessEnv") == 0)
            {
                if (!NetWorkControl::Go::ServerControl::handle_process_env(line, lineCount, resultText, buffer, net_imported, str_vars))
                {
                    break;
                }
            }
            else if (line.find("GetWiFiPacket") == 0)
            {
                if (!NetWorkControl::Go::WiFiControl::handle_get_wifi_packet(line, lineCount, resultText, buffer, net_imported))
                {
                    break;
                }
            }
            else if (line.find("GetWiFiStats") == 0)
            {
                if (!NetWorkControl::Go::WiFiControl::handle_get_wifi_stats(line, lineCount, resultText, buffer, net_imported))
                {
                    break;
                }
            }
            else if (line.find("StartWiFiCapture") == 0)
            {
                if (!NetWorkControl::Go::WiFiControl::handle_start_wifi_capture(line, lineCount, resultText, buffer, net_imported, str_vars))
                {
                    break;
                }
            }
            else if (line.find("StopWiFiCapture") == 0)
            {
                if (!NetWorkControl::Go::WiFiControl::handle_stop_wifi_capture(line, lineCount, resultText, buffer, net_imported))
                {
                    break;
                }
            }
            else if (line.find("FindAllDevs") == 0)
            {
                if (!NetWorkControl::Go::WiFiControl::Device::hanlde_find_all_devs(line, lineCount, resultText, buffer, net_imported))
                {
                    break;
                }
            }
            else if (line.find("OpenLive") == 0)
            {
                if (!NetWorkControl::Go::WiFiControl::Device::handle_open_live(line, lineCount, resultText, buffer, net_imported, str_vars))
                {
                    break;
                }
            }
            else if (line.find("OpenOffline") == 0)
            {
                if (!NetWorkControl::Go::WiFiControl::Device::handle_open_offline(line, lineCount, resultText, buffer, net_imported, str_vars))
                {
                    break;
                }
            }
            else if (line.find("NewInactiveHandleSetSnaplen") == 0)
            {
                if (!NetWorkControl::Go::WiFiControl::Device::handle_new_inactive_handle_set_snaplen(line, lineCount, resultText, buffer, net_imported))
                {
                    break;
                }
            }
            else if (line.find("NewInactiveHandleEnabledHandle") == 0)
            {
                if (!NetWorkControl::Go::WiFiControl::Device::handle_new_inactive_handle_enabled_handle(line, lineCount, resultText, buffer, net_imported))
                {
                    break;
                }
            }
            else if (line.find("NewInactiveHandleNewPacketSource") == 0)
            {
                if (!NetWorkControl::Go::WiFiControl::Device::handle_new_inactive_handle_new_packet_source(line, lineCount, resultText, buffer, net_imported, str_vars))
                {
                    break;
                }
            }
            else if (line.find("NewInactiveHandleSetBPFFilter") == 0)
            {
                if (!NetWorkControl::Go::WiFiControl::Device::handle_new_inactive_handle_set_bpf_filter(line, lineCount, resultText, buffer, net_imported, str_vars))
                {
                    break;
                }
            }
            else if (line.find("NewInactiveHandleSetBufferSize") == 0)
            {
                if (!NetWorkControl::Go::WiFiControl::Device::handle_new_inactive_handle_set_buffer_size(line, lineCount, resultText, buffer, net_imported))
                {
                    break;
                }
            }
            else if (line.find("NewInactiveHandleSetimmediateMode") == 0)
            {
                if (!NetWorkControl::Go::WiFiControl::Device::handle_new_inactive_handle_set_immediate_mode(line, lineCount, resultText, buffer, net_imported))
                {
                    break;
                }
            }
            else if (line.find("NewInactiveHandleSetPromisc") == 0)
            {
                if (!NetWorkControl::Go::WiFiControl::Device::handle_new_inactive_handle_set_promisc(line, lineCount, resultText, buffer, net_imported))
                {
                    break;
                }
            }
            else if (line.find("NewInactiveHandleSetTimeout") == 0)
            {
                if (!NetWorkControl::Go::WiFiControl::Device::handle_new_inactive_handle_set_timeout(line, lineCount, resultText, buffer, net_imported))
                {
                    break;
                }
            }
            else if (line.find("ZeroCopyReadPacketData") == 0)
            {
                if (!NetWorkControl::Go::WiFiControl::Device::handle_zero_copy_read_packet_data(line, lineCount, resultText, buffer, net_imported))
                {
                    break;
                }
            }
            else if (line.find("NewPacketSourceLiveCapture") == 0)
            {
                if (!NetWorkControl::Go::WiFiControl::GetPacket::handle_new_packet_source_live_capture(line, lineCount, resultText, buffer, net_imported))
                {
                    break;
                }
            }
            else if (line.find("NewPacketSourceErrorLivecapture") == 0)
            {
                if (!NetWorkControl::Go::WiFiControl::GetPacket::handle_new_packet_source_error_live_capture(line, lineCount, resultText, buffer, net_imported, str_vars))
                {
                    break;
                }
            }
            else if (line.find("NewPacketSourceDecodeOption") == 0)
            {
                if (!NetWorkControl::Go::WiFiControl::GetPacket::handle_new_packet_source_decode_option(line, lineCount, resultText, buffer, net_imported, str_vars))
                {
                    break;
                }
            }
            else if (line.find("NewPacketSourceDecodeOptionByte") == 0)
            {
                if (!NetWorkControl::Go::WiFiControl::GetPacket::handle_new_packet_source_decode_option_byte(line, lineCount, resultText, buffer, net_imported, str_vars))
                {
                    break;
                }
            }
            else if (line.find("NewPacketSourceDecodeOptionZeroAllocation") == 0)
            {
                if (!NetWorkControl::Go::WiFiControl::GetPacket::handle_new_packet_source_decode_option_zero_allocation(line, lineCount, resultText, buffer, net_imported))
                {
                    break;
                }
            }
            else if (line.find("NewPacketSourcePacket") == 0)
            {
                if (!NetWorkControl::Go::WiFiControl::GetPacket::handle_new_packet_source_packet(line, lineCount, resultText, buffer, net_imported))
                {
                    break;
                }
            }
            else if (line.find("PacketSourceNextPacketDetail") == 0)
            {
                if (!NetWorkControl::Go::WiFiControl::GetPacket::handle_packet_source_next_packet_detail(line, lineCount, resultText, buffer, net_imported))
                {
                    break;
                }
            }
            else if (line.find("PacketSourceNextPacket") == 0)
            {
                if (!NetWorkControl::Go::WiFiControl::PacketAnalizer::handle_packet_source_next_packet(line, lineCount, resultText, buffer, net_imported, str_vars))
                {
                    break;
                }
            }
            else if (line.find("PacketNetworkLayerInspect") == 0)
            {
                if (!NetWorkControl::Go::WiFiControl::PacketAnalizer::handle_packet_network_layer_inspect(line, lineCount, resultText, buffer, net_imported))
                {
                    break;
                }
            }
            else if (line.find("PacketTransportInspectC") == 0)
            {
                if (!NetWorkControl::Go::WiFiControl::PacketAnalizer::handle_packet_transport_inspect_c(line, lineCount, resultText, buffer, net_imported))
                {
                    break;
                }
            }
            else if (line.find("PacketAppInspectApplicationC") == 0)
            {
                if (!NetWorkControl::Go::WiFiControl::PacketAnalizer::handle_packet_app_inspect_application_c(line, lineCount, resultText, buffer, net_imported))
                {
                    break;
                }
            }
            else if (line.find("PacketDataInspectPacketDataC") == 0)
            {
                if (!NetWorkControl::Go::WiFiControl::PacketAnalizer::handle_packet_data_inspect_packet_data_c(line, lineCount, resultText, buffer, net_imported))
                {
                    break;
                }
            }
            else if (line.find("PacketNewSerializeBufferBuildUDPPC") == 0)
            {
                if (!NetWorkControl::Go::WiFiControl::SendORCreate::handle_packet_new_serialize_buffer_build_udpp_c(line, lineCount, resultText, buffer, net_imported, str_vars))
                {
                    break;
                }
            }
            else if (line.find("HandleWritePacketDataC") == 0)
            {
                if (!NetWorkControl::Go::WiFiControl::SendORCreate::handle_handle_write_packet_data_c(line, lineCount, resultText, buffer, net_imported, str_vars))
                {
                    break;
                }
            }

            /**
             *
             * @brief Assembly NetworkAPI
             *
             */
            else if (line.find("BuildIPv4HeaderASM") == 0)
            {
                if (!NetWorkControl::Assembly::handle_build_ipv4_header_ASM(line, lineCount, resultText, buffer, net_imported, str_vars))
                {
                    break;
                }
            }

            /**
             *
             * @brief RPC
             *
             */
            else if (line.find("RpcNsBuidingExportA") == 0)
            {
                if (!ServiceInterfaceControl::handle_rpc_ns_binding_export_a(line, lineCount, resultText, buffer, rpc_imported))
                {
                    break;
                }
            }
            else if (line.find("RpcNsBindingExportPnPA") == 0)
            {
                if (!ServiceInterfaceControl::handle_rpc_ns_binding_export_pn_pa(line, lineCount, resultText, buffer, rpc_imported))
                {
                    break;
                }
            }
            else if (line.find("RpcNsBindingExportW") == 0)
            {
                if (!ServiceInterfaceControl::handle_rpc_ns_binding_export_w(line, lineCount, resultText, buffer, rpc_imported))
                {
                    break;
                }
            }
            else if (line.find("RpcNsBindingImportBeginW") == 0)
            {
                if (!ServiceInterfaceControl::handle_rpc_ns_binding_import_begin_w(line, lineCount, resultText, buffer, rpc_imported))
                {
                    break;
                }
            }

            /**
             *
             * @brief mmeapi.h
             *
             */
            else if (line.find("AuxGetDevCapsW") == 0)
            {
                if (!DesktopControl::handle_aux_get_dev_caps_w(line, lineCount, resultText, buffer, windows_api_imported))
                {
                    break;
                }
            }
            else if (line.find("AuxGetNumDevs") == 0)
            {
                if (!DesktopControl::handle_aux_get_num_devs(line, lineCount, resultText, buffer, windows_api_imported))
                {
                    break;
                }
            }

            /**
             *
             * @brief file library functions
             *
             */
            else if (line.find("AreFileApisANSI") == 0)
            {
                if (!FileControl::handle_are_file_apis_ansi(line, lineCount, resultText, buffer, file_imported))
                {
                    break;
                }
            }
            else if (line.find("CompareFileTime") == 0)
            {
                if (!FileControl::handle_compare_file_time(line, lineCount, resultText, buffer, file_imported))
                {
                    break;
                }
            }
            else if (line.find("CreateDirectory2W") == 0)
            {
                if (!FileControl::handle_create_directory_2w(line, lineCount, resultText, buffer, file_imported))
                {
                    break;
                }
            }
            else if (line.find("CreateFileW") == 0)
            {
                if (!FileControl::handle_create_file_w(line, lineCount, resultText, buffer, file_imported))
                {
                    break;
                }
            }
            else if (line.find("DeleteFileW") == 0)
            {
                if (!FileControl::handle_delete_file_w(line, lineCount, resultText, buffer, file_imported))
                {
                    break;
                }
            }
            else if (line.find("FileTimeToLocalFileTime") == 0)
            {
                if (!FileControl::handle_file_time_to_local_file_time(line, lineCount, resultText, buffer, file_imported))
                {
                    break;
                }
            }
            else if (line.find("FindChangeNotification") == 0)
            {
                if (!FileControl::handle_fild_change_notification(line, lineCount, resultText, buffer, file_imported))
                {
                    break;
                }
            }
            else if (line.find("FindFirstFileExW") == 0)
            {
                if (!FileControl::handle_find_first_file_ex_w(line, lineCount, resultText, buffer, file_imported))
                {
                    break;
                }
            }
            else if (line.find("FindFirstStreamW") == 0)
            {
                if (!FileControl::handle_find_first_stream_w(line, lineCount, resultText, buffer, file_imported))
                {
                    break;
                }
            }
            else if (line.find("FindFirstVolumeW") == 0)
            {
                if (!FileControl::handle_find_first_volume_w(line, lineCount, resultText, buffer, file_imported))
                {
                    break;
                }
            }
            else if (line.find("GetCompressedFileSizeW") == 0)
            {
                if (!FileControl::handle_get_compressed_file_size_w(line, lineCount, resultText, buffer, file_imported))
                {
                    break;
                }
            }
            else if (line.find("GetDiskFreeSpaceExW") == 0)
            {
                if (!FileControl::handle_get_disk_free_space_ex_w(line, lineCount, resultText, buffer, file_imported))
                {
                    break;
                }
            }
            else if (line.find("GetDiskFreeSpaceW") == 0)
            {
                if (!FileControl::handle_get_disk_free_space_w(line, lineCount, resultText, buffer, file_imported))
                {
                    break;
                }
            }
            else if (line.find("GetDriveTypeW") == 0)
            {
                if (!FileControl::handle_get_drive_type_w(line, lineCount, resultText, buffer, file_imported))
                {
                    break;
                }
            }
            else if (line.find("GetFileAttributesExW") == 0)
            {
                if (!FileControl::handle_get_file_attributes_ex_w(line, lineCount, resultText, buffer, file_imported))
                {
                    break;
                }
            }
            else if (line.find("GetFileAttributesW") == 0)
            {
                if (!FileControl::handle_get_file_attributes_w(line, lineCount, resultText, buffer, file_imported))
                {
                    break;
                }
            }
            else if (line.find("GetFileSizeEx") == 0)
            {
                if (!FileControl::handle_get_file_size_ex(line, lineCount, resultText, buffer, file_imported))
                {
                    break;
                }
            }
            else if (line.find("GetFileTime") == 0)
            {
                if (!FileControl::handle_get_file_time(line, lineCount, resultText, buffer, file_imported))
                {
                    break;
                }
            }
            else if (line.find("GetFileType") == 0)
            {
                if (!FileControl::handle_get_file_type(line, lineCount, resultText, buffer, file_imported))
                {
                    break;
                }
            }
            else if (line.find("GetFinalPathNameByHandleW") == 0)
            {
                if (!FileControl::handle_get_final_path_name_by_handle_w(line, lineCount, resultText, buffer, file_imported))
                {
                    break;
                }
            }
            else if (line.find("GetFullPathNameW") == 0)
            {
                if (!FileControl::handle_get_full_path_name_w(line, lineCount, resultText, buffer, file_imported))
                {
                    break;
                }
            }
            else if (line.find("Chtimes") == 0)
            {
                if (!FileControl::Go::handle_chtimes(line, lineCount, resultText, buffer, file_imported, str_vars))
                {
                    break;
                }
            }
            else if (line.find("CreateTemp") == 0)
            {
                if (!FileControl::Go::handle_create_temp(line, lineCount, resultText, buffer, file_imported, str_vars))
                {
                    break;
                }
            }
            else if (line.find("OpenFile") == 0)
            {
                if (!FileControl::Go::handle_open_file(line, lineCount, resultText, buffer, file_imported, str_vars))
                {
                    break;
                }
            }
            else if (line.find("OpenFileAppend") == 0)
            {
                if (!FileControl::Go::handle_open_file_append(line, lineCount, resultText, buffer, file_imported, str_vars))
                {
                    break;
                }
            }
            else if (line.find("OpenInRoot") == 0)
            {
                if (!FileControl::Go::handle_open_in_root(line, lineCount, resultText, buffer, file_imported, str_vars))
                {
                    break;
                }
            }
            else if (line.find("ExpandEnv") == 0)
            {
                if (!FileControl::Go::handle_expand_env(line, lineCount, resultText, buffer, file_imported, str_vars))
                {
                    break;
                }
            }
            else if (line.find("GetEnv") == 0)
            {
                if (!FileControl::Go::handle_get_env(line, lineCount, resultText, buffer, file_imported, str_vars))
                {
                    break;
                }
            }
            else if (line.find("LookupEnv") == 0)
            {
                if (!FileControl::Go::handle_lookup_env(line, lineCount, resultText, buffer, file_imported, str_vars))
                {
                    break;
                }
            }

            /**
             *
             * @brief thread relational functions
             *
             */
            else if (line.find("misleep") == 0)
            {
                if (!thread::handle_misleep(line, lineCount, resultText, buffer, thread_imported))
                {
                    break;
                }
            }
            else if (line.find("ssleep") == 0)
            {
                if (!thread::handle_ssleep(line, lineCount, resultText, buffer, thread_imported))
                {
                    break;
                }
            }
            else if (line.find("msleep") == 0)
            {
                if (!thread::handle_msleep(line, lineCount, resultText, buffer, thread_imported))
                {
                    break;
                }
            }
            else if (line.find("hsleep") == 0)
            {
                if (!thread::handle_hsleep(line, lineCount, resultText, buffer, thread_imported))
                {
                    break;
                }
            }

            else
            {
                resultText += ErrorLogic::build_msg(lineCount, "Unknown command '" + line + "'");
                ErrorLogic::highlight_line(buffer, lineCount);
                break;
            }
        }

        if (resultText.empty())
        {
            resultText = "Done (No output)";
            Hacking::handle_send_to_hacking_py("UIOutput()",
                                               lineCount,
                                               "Create File failed: " + std::to_string(GetLastError()));
        }
        console_output.set_text(resultText);
    }

    void apply_css()
    {
        auto css_provider = Gtk::CssProvider::create();

        try
        {
            css_provider->load_from_path("src/ui/asset/style.css");
        }
        catch (const Gtk::CssParserError &ex)
        {
            g_warning("CSS syntax error: %s", ex.what());
        }
        catch (const Glib::Error &ex)
        {
            g_warning("CSS 読み込みエラー: %s", ex.what());
        }

        Gtk::StyleContext::add_provider_for_display(
            Gdk::Display::get_default(),
            css_provider,
            GTK_STYLE_PROVIDER_PRIORITY_USER);
    }

    bool on_key_pressed(guint keyval, guint keycode, Gdk::ModifierType state)
    {
        return false;
    }
};

#endif // UI_HPP