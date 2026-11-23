#ifndef NETWORKCONTROLS_HPP
#define NETWORKCONTROLS_HPP

#include <windows.h>
#include <wlanapi.h>

#include <string>
#include <regex>
#include <memory>
#include <map>

#include "../../ErrorLogic.hpp"
#include "../../ErrorMessages/Messages.hpp"

#include "NetWorkController/NetWorkConfigController.hpp"

#include "UCharToStringMatch.hpp"
#include "LPCWSTRToString.hpp"

namespace NetWorkControl
{
    namespace Go
    {
        namespace WiFiControl
        {
            namespace Device
            {
                /**
                 *
                 * @brief FindAllDevs
                 *
                 */
                inline bool hanlde_find_all_devs(const std::string &line,
                                                 int line_num,
                                                 std::string &result_text,
                                                 Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                 bool is_imported)
                {
                    if (!is_imported)
                    {
                        ImportError::is_net_imported(line_num, result_text, buffer, is_imported, "FindAllDevs()");
                        return false;
                    }

                    static const std::regex find_all_devs_re("FindAllDevs\\(\\);");
                    std::smatch match;

                    if (std::regex_search(line, match, find_all_devs_re))
                    {
                        try
                        {
                            return handle_find_all_devs_sub_func(line_num, result_text, buffer);
                        }
                        catch (EX_IA ia)
                        {
                            NetWorkError::handle_net_work_invalid_argument(line_num, result_text, buffer);
                            return false;
                        }
                        catch (EX_E e)
                        {
                            NetWorkError::handle_net_work_exception(line_num, result_text, buffer, "FindAllDevs");
                            return false;
                        }
                    }

                    NetWorkError::handle_net_work_call_error(line_num, result_text, buffer, "FindAllDevs");
                    return false;
                }

                /**
                 *
                 * @brief OpenLive function.
                 *
                 */
                inline bool handle_open_live(const std::string &line,
                                             int line_num,
                                             std::string &result_text,
                                             Glib::RefPtr<Gtk::TextBuffer> buffer,
                                             bool is_imported,
                                             const std::map<std::string, std::string> &str_vars)
                {
                    if (!is_imported)
                    {
                        ImportError::is_net_imported(line_num, result_text, buffer, is_imported, "OpenLive()");
                        return false;
                    }

                    static const std::regex open_live_re("OpenLive\\(\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\);");
                    std::smatch match;

                    if (std::regex_search(line, match, open_live_re))
                    {
                        try
                        {
                            int32_t snaplen = std::stoi(match[2]);

                            return handle_open_live_sub_func(UCharToStringMatch(str_vars, 1, match), snaplen, line_num, result_text, buffer);
                        }
                        catch (EX_IA ia)
                        {
                            NetWorkError::handle_net_work_invalid_argument(line_num, result_text, buffer);
                            return false;
                        }
                        catch (EX_E e)
                        {
                            NetWorkError::handle_net_work_exception(line_num, result_text, buffer, "OpenLive");
                            return false;
                        }
                    }

                    NetWorkError::handle_net_work_call_error(line_num, result_text, buffer, "OpenLive");
                    return false;
                }

                /**
                 *
                 * @brief OpenOffline function.
                 *
                 * @param fileName
                 *
                 */
                inline bool handle_open_offline(const std::string &line,
                                                int line_num,
                                                std::string &result_text,
                                                Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                bool is_imported,
                                                const std::map<std::string, std::string> &str_vars)
                {
                    if (!is_imported)
                    {
                        ImportError::is_net_imported(line_num, result_text, buffer, is_imported, "OpenOffline()");
                        return false;
                    }

                    static const std::regex open_offline_re("OpenOffline\\(\\s*([^;]+)\\s*\\);");
                    std::smatch match;

                    if (std::regex_search(line, match, open_offline_re))
                    {
                        try
                        {
                            return handle_open_offline_sub_func(UCharToStringMatch(str_vars, 1, match), line_num, result_text, buffer);
                        }
                        catch (EX_IA ia)
                        {
                            NetWorkError::handle_net_work_invalid_argument(line_num, result_text, buffer);
                            return false;
                        }
                        catch (EX_E e)
                        {
                            NetWorkError::handle_net_work_exception(line_num, result_text, buffer, "OpenOffline");
                            return false;
                        }
                    }

                    NetWorkError::handle_net_work_call_error(line_num, result_text, buffer, "OpenOffline");
                    return false;
                }

                /**
                 *
                 * @brief NewInactiveHandleSetSnaplen function
                 *
                 * @param deviceCode
                 * @param byteCount
                 *
                 */
                inline bool handle_new_inactive_handle_set_snaplen(const std::string &line,
                                                                   int line_num,
                                                                   std::string &result_text,
                                                                   Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                                   bool is_imported)
                {
                    if (!is_imported)
                    {
                        ImportError::is_net_imported(line_num, result_text, buffer, is_imported, "NewInactiveHandleSetSnaplen()");
                        return false;
                    }

                    static const std::regex new_inactive_handle_set_snaplen_re("NewInactiveHandleSetSnaplen\\(\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\);");
                    std::smatch match;

                    if (std::regex_search(line, match, new_inactive_handle_set_snaplen_re))
                    {
                        try
                        {
                            int deviceCode = std::stoi(match[1]);
                            int byteCount = std::stoi(match[2]);

                            return handle_new_inactive_handle_set_snaplen_sub_func(deviceCode, byteCount, line_num, result_text, buffer);
                        }
                        catch (EX_IA ia)
                        {
                            NetWorkError::handle_net_work_invalid_argument(line_num, result_text, buffer);
                            return false;
                        }
                        catch (EX_E e)
                        {
                            NetWorkError::handle_net_work_exception(line_num, result_text, buffer, "NewInactiveHandleSetSnaplen");
                            return false;
                        }
                    }

                    NetWorkError::handle_net_work_call_error(line_num, result_text, buffer, "NewInactiveHandleSetSnaplen");
                    return false;
                }

                /**
                 *
                 * @brief NewInactiveHandleEnabledHandle function
                 * 
                 * @param deviceCode
                 *
                 */
                inline bool handle_new_inactive_handle_enabled_handle(const std::string &line,
                                                                      int line_num,
                                                                      std::string &result_text,
                                                                      Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                                      bool is_imported)
                {
                    if (!is_imported)
                    {
                        ImportError::is_net_imported(line_num, result_text, buffer, is_imported, "NewInactiveHandleEnabledHandle()");
                        return false;
                    }

                    static const std::regex new_inactive_handle_enabled_handle_re("NewInactiveHandleEnabledHandle\\(\\s*([^;]+)\\s*\\);");
                    std::smatch match;

                    if (std::regex_search(line, match, new_inactive_handle_enabled_handle_re))
                    {
                        try
                        {
                            int deviceCode = std::stoi(match[1]);

                            return handle_new_inactive_handle_enabled_handle_sub_func(deviceCode, line_num, result_text, buffer);
                        }
                        catch (EX_IA ia)
                        {
                            NetWorkError::handle_net_work_invalid_argument(line_num, result_text, buffer);
                            return false;
                        }
                        catch (EX_E e)
                        {
                            NetWorkError::handle_net_work_exception(line_num, result_text, buffer, "NewInactiveHandleEnabledHandle");
                            return false;
                        }
                    }

                    NetWorkError::handle_net_work_call_error(line_num, result_text, buffer, "NewInactiveHandleEnabledHandle");
                    return false;
                }

                /**
                 *
                 * @brief NewInactiveHandleNewPacketSource function
                 *
                 * @param deviceCode
                 * @param expr
                 *
                 */
                inline bool handle_new_inactive_handle_new_packet_source(const std::string &line,
                                                                         int line_num,
                                                                         std::string &result_text,
                                                                         Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                                         bool is_imported,
                                                                         const std::map<std::string, std::string> &str_vars)
                {
                    if (!is_imported)
                    {
                        ImportError::is_net_imported(line_num, result_text, buffer, is_imported, "NewInactiveHandleNewPacketSource()");
                        return false;
                    }

                    static const std::regex new_inactive_handle_new_packet_source_re("NewInactiveHandleNewPacketSource\\(\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\);");
                    std::smatch match;

                    if (std::regex_search(line, match, new_inactive_handle_new_packet_source_re))
                    {
                        try
                        {
                            int deviceCode = std::stoi(match[1]);

                            return handle_new_inactive_handle_new_packet_source_sub_func(deviceCode, UCharToStringMatch(str_vars, 2, match), line_num, result_text, buffer);
                        }
                        catch (EX_IA ia)
                        {
                            NetWorkError::handle_net_work_invalid_argument(line_num, result_text, buffer);
                            return false;
                        }
                        catch (EX_E e)
                        {
                            NetWorkError::handle_net_work_exception(line_num, result_text, buffer, "NewInactiveHandleNewPacketSource");
                            return false;
                        }
                    }

                    NetWorkError::handle_net_work_call_error(line_num, result_text, buffer, "NewInactiveHandleNewPacketSource");
                    return false;
                }

                /**
                 *
                 * @brief NewInactiveHandleSetBPFFilter function
                 *
                 * @param deviceCode
                 * @param expr
                 *
                 */
                inline bool handle_new_inactive_handle_set_bpf_filter(const std::string &line,
                                                                      int line_num,
                                                                      std::string &result_text,
                                                                      Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                                      bool is_imported,
                                                                      const std::map<std::string, std::string> &str_vars)
                {
                    if (!is_imported)
                    {
                        ImportError::is_net_imported(line_num, result_text, buffer, is_imported, "NewInactiveHandleSetBPFFilter()");
                        return false;
                    }

                    static const std::regex new_inactive_handle_set_bpf_filter_re("NewInactiveHandleSetBPFFilter\\(\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\);");
                    std::smatch match;

                    if (std::regex_search(line, match, new_inactive_handle_set_bpf_filter_re))
                    {
                        try
                        {
                            int deviceCode = std::stoi(match[1]);

                            return handle_new_inactive_handle_set_bpf_filter_sub_func(deviceCode, UCharToStringMatch(str_vars, 2, match), line_num, result_text, buffer);
                        }
                        catch (EX_IA ia)
                        {
                            NetWorkError::handle_net_work_invalid_argument(line_num, result_text, buffer);
                            return false;
                        }
                        catch (EX_E e)
                        {
                            NetWorkError::handle_net_work_exception(line_num, result_text, buffer, "NewInactiveHandleSetBPFFilter");
                            return false;
                        }
                    }

                    NetWorkError::handle_net_work_call_error(line_num, result_text, buffer, "NewInactiveHandleSetBPFFilter");
                    return false;
                }

                /**
                 *
                 * @brief NewInactiveHandleSetBufferSize function.
                 *
                 * @param deviceCode
                 * @param bufferSize if 0 <= | > 1024  --> ERROR
                 *
                 */
                inline bool handle_new_inactive_handle_set_buffer_size(const std::string &line,
                                                                       int line_num,
                                                                       std::string &result_text,
                                                                       Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                                       bool is_imported)
                {
                    if (!is_imported)
                    {
                        ImportError::is_net_imported(line_num, result_text, buffer, is_imported, "NewInactiveHandleSetBufferSize()");
                        return false;
                    }

                    static const std::regex new_inactive_handle_set_buffer_size_re("NewInactiveHandleSetBufferSize\\(\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\);");
                    std::smatch match;

                    if (std::regex_search(line, match, new_inactive_handle_set_buffer_size_re))
                    {
                        try
                        {
                            int deviceCode = std::stoi(match[1]);
                            int bufferSize = std::stoi(match[2]);

                            return handle_new_inactive_handle_set_buffer_size_sub_func(deviceCode, bufferSize, line_num, result_text, buffer);
                        }
                        catch (EX_IA ia)
                        {
                            NetWorkError::handle_net_work_invalid_argument(line_num, result_text, buffer);
                            return false;
                        }
                        catch (EX_E e)
                        {
                            NetWorkError::handle_net_work_exception(line_num, result_text, buffer, "NewInactiveHandleSetBufferSize");
                            return false;
                        }
                    }

                    NetWorkError::handle_net_work_call_error(line_num, result_text, buffer, "NewInactiveHandleSetBufferSize");
                    return false;
                }

                /**
                 *
                 * @brief NewInactiveHandleSetimmediateMode function
                 *
                 * @param deviceCode
                 *
                 */
                inline bool handle_new_inactive_handle_set_immediate_mode(const std::string &line,
                                                                          int line_num,
                                                                          std::string &result_text,
                                                                          Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                                          bool is_imported)
                {
                    if (!is_imported)
                    {
                        ImportError::is_net_imported(line_num, result_text, buffer, is_imported, "NewInactiveHandleSetimmediateMode()");
                        return false;
                    }

                    static const std::regex new_inactive_handle_set_immediate_mode_re("NewInactiveHandleSetimmediateMode\\(\\s*([^;]+)\\s*\\);");
                    std::smatch match;

                    if (std::regex_search(line, match, new_inactive_handle_set_immediate_mode_re))
                    {
                        try
                        {
                            int deviceCode = std::stoi(match[1]);

                            return handle_new_inactive_handle_set_immediate_mode_sub_func(deviceCode, line_num, result_text, buffer);
                        }
                        catch (EX_IA ia)
                        {
                            NetWorkError::handle_net_work_invalid_argument(line_num, result_text, buffer);
                            return false;
                        }
                        catch (EX_E e)
                        {
                            NetWorkError::handle_net_work_exception(line_num, result_text, buffer, "NewInactiveHandleSetimmediateMode");
                            return false;
                        }
                    }

                    NetWorkError::handle_net_work_call_error(line_num, result_text, buffer, "NewInactiveHandleSetimmediateMode");
                    return false;
                }

                /**
                 *
                 * @brief NewInactiveHandleSetPromisc function.
                 *
                 * @param deviceCode
                 *
                 */
                inline bool handle_new_inactive_handle_set_promisc(const std::string &line,
                                                                   int line_num,
                                                                   std::string &result_text,
                                                                   Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                                   bool is_imported)

                {
                    if (!is_imported)
                    {
                        ImportError::is_net_imported(line_num, result_text, buffer, is_imported, "NewInactiveHandleSetPromisc()");
                        return false;
                    }

                    static const std::regex new_inactive_handle_set_promisc_re("NewInactiveHandleSetPromisc\\(\\s*([^;]+)\\s*\\);");
                    std::smatch match;

                    if (std::regex_search(line, match, new_inactive_handle_set_promisc_re))
                    {
                        try
                        {
                            int deviceCode = std::stoi(match[1]);

                            return handle_new_inactive_handle_set_promisc_sub_func(deviceCode, line_num, result_text, buffer);
                        }
                        catch (EX_IA ia)
                        {
                            NetWorkError::handle_net_work_invalid_argument(line_num, result_text, buffer);
                            return false;
                        }
                        catch (EX_E e)
                        {
                            NetWorkError::handle_net_work_exception(line_num, result_text, buffer, "NewInactiveHandleSetPromisc");
                            return false;
                        }
                    }

                    NetWorkError::handle_net_work_call_error(line_num, result_text, buffer, "NewInactiveHandleSetPromisc");
                    return false;
                }

                /**
                 *
                 * @brief NewInactiveHandleSetTimeout function
                 *
                 * @param deviceCode
                 *
                 */
                inline bool handle_new_inactive_handle_set_timeout(const std::string &line,
                                                                   int line_num,
                                                                   std::string &result_text,
                                                                   Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                                   bool is_imported)
                {
                    if (!is_imported)
                    {
                        ImportError::is_net_imported(line_num, result_text, buffer, is_imported, "NewInactiveHandleSetTimeout()");
                        return false;
                    }

                    static const std::regex new_inactive_handle_set_timeout_re("NewInactiveHandleSetTimeout\\(\\s*([^;]+)\\s*\\);");
                    std::smatch match;

                    if (std::regex_search(line, match, new_inactive_handle_set_timeout_re))
                    {
                        try
                        {
                            int deviceCode = std::stoi(match[1]);

                            return handle_new_inactive_handle_set_timeout_sub_func(deviceCode, line_num, result_text, buffer);
                        }
                        catch (EX_IA ia)
                        {
                            NetWorkError::handle_net_work_invalid_argument(line_num, result_text, buffer);
                            return false;
                        }
                        catch (EX_E e)
                        {
                            NetWorkError::handle_net_work_exception(line_num, result_text, buffer, "NewInactiveHandleSetTimeout");
                            return false;
                        }
                    }

                    NetWorkError::handle_net_work_call_error(line_num, result_text, buffer, "NewInactiveHandleSetTimeout");
                    return false;
                }

                /**
                 *
                 * @brief ZeroCopyReadPacketData function
                 *
                 * @param deviceCode
                 * @param snaplen
                 *
                 */
                inline bool handle_zero_copy_read_packet_data(const std::string &line,
                                                              int line_num,
                                                              std::string &result_text,
                                                              Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                              bool is_imported)
                {
                    if (!is_imported)
                    {
                        ImportError::is_net_imported(line_num, result_text, buffer, is_imported, "ZeroCopyReadPacketData()");
                        return false;
                    }

                    static const std::regex zero_copy_read_packet_data_re("ZeroCopyReadPacketData\\(\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\);");
                    std::smatch match;

                    if (std::regex_search(line, match, zero_copy_read_packet_data_re))
                    {
                        try
                        {
                            int deviceCode = std::stoi(match[1]);
                            int snaplen = std::stoi(match[2]);

                            return handle_zero_copy_read_packet_data_sub_func(deviceCode, snaplen, line_num, result_text, buffer);
                        }
                        catch (EX_IA ia)
                        {
                            NetWorkError::handle_net_work_invalid_argument(line_num, result_text, buffer);
                            return false;
                        }
                        catch (EX_E e)
                        {
                            NetWorkError::handle_net_work_exception(line_num, result_text, buffer, "ZeroCopyReadPacketData");
                            return false;
                        }
                    }

                    NetWorkError::handle_net_work_call_error(line_num, result_text, buffer, "ZeroCopyReadPacketData");
                    return false;
                }
            }

            namespace GetPacket
            {
                /**
                 *
                 * @brief NewPacketSourceLiveCapture fucntion
                 *
                 */
                inline bool handle_new_packet_source_live_capture(const std::string &line,
                                                                  int line_num,
                                                                  std::string &result_text,
                                                                  Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                                  bool is_imported)
                {
                    if (!is_imported)
                    {
                        ImportError::is_net_imported(line_num, result_text, buffer, is_imported, "NewPacketSourceLiveCapture()");
                        return false;
                    }

                    static const std::regex new_packet_source_live_capture_re("NewPacketSourceLiveCapture\\(\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\);");
                    std::smatch match;

                    if (std::regex_search(line, match, new_packet_source_live_capture_re))
                    {
                        try
                        {
                            int deviceCode = std::stoi(match[1]);
                            int snapLen = std::stoi(match[2]);
                            int boolean = std::stoi(match[3]);
                            int timeOut = std::stoi(match[4]);

                            bool _boolean;
                            if (boolean == 0)
                            {
                                _boolean = false;
                            }
                            else if (boolean == 1)
                            {
                                _boolean = true;
                            }
                            else
                            {
                                return false;
                            }

                            return handle_new_packet_source_live_capture_sub_func(deviceCode, snapLen, _boolean, timeOut, line_num, result_text, buffer);
                        }
                        catch (EX_IA ia)
                        {
                            NetWorkError::handle_net_work_invalid_argument(line_num, result_text, buffer);
                            return false;
                        }
                        catch (EX_E e)
                        {
                            NetWorkError::handle_net_work_exception(line_num, result_text, buffer, "NewPacketSourceLiveCapture");
                            return false;
                        }
                    }

                    NetWorkError::handle_net_work_call_error(line_num, result_text, buffer, "NewPacketSourceLiveCapture");
                    return false;
                }

                /**
                 *
                 * @brief NewPacketSourceErrorLivecapture function
                 *
                 * @param file
                 *
                 */
                inline bool handle_new_packet_source_error_live_capture(const std::string &line,
                                                                        int line_num,
                                                                        std::string &result_text,
                                                                        Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                                        bool is_imported,
                                                                        const std::map<std::string, std::string> &str_vars)
                {
                    if (!is_imported)
                    {
                        ImportError::is_net_imported(line_num, result_text, buffer, is_imported, "NewPacketSourceErrorLivecapture()");
                        return false;
                    }

                    static const std::regex new_packet_source_error_live_capture_re("NewPacketSourceErrorLivecapture\\(\\s*([^;]+)\\s*\\);");
                    std::smatch match;

                    if (std::regex_search(line, match, new_packet_source_error_live_capture_re))
                    {
                        try
                        {
                            return handle_new_packet_source_error_live_capture_sub_func(UCharToStringMatch(str_vars, 1, match), line_num, result_text, buffer);
                        }
                        catch (EX_IA ia)
                        {
                            NetWorkError::handle_net_work_invalid_argument(line_num, result_text, buffer);
                            return false;
                        }
                        catch (EX_E e)
                        {
                            NetWorkError::handle_net_work_exception(line_num, result_text, buffer, "NewPacketSourceErrorLivecapture");
                            return false;
                        }
                    }

                    NetWorkError::handle_net_work_call_error(line_num, result_text, buffer, "NewPacketSourceErrorLivecapture");
                    return false;
                }

                /**
                 *
                 * @brief NewPacketSourceDecodeOption function
                 *
                 * @param file
                 *
                 */
                inline bool handle_new_packet_source_decode_option(const std::string &line,
                                                                   int line_num,
                                                                   std::string &result_text,
                                                                   Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                                   bool is_imported,
                                                                   const std::map<std::string, std::string> &str_vars)
                {
                    if (!is_imported)
                    {
                        ImportError::is_net_imported(line_num, result_text, buffer, is_imported, "NewPacketSourceDecodeOption()");
                        return false;
                    }

                    static const std::regex new_packet_source_decode_option_re("NewPacketSourceDecodeOption\\(\\s*([^;]+)\\s*\\);");
                    std::smatch match;

                    if (std::regex_search(line, match, new_packet_source_decode_option_re))
                    {
                        try
                        {
                            return handle_new_packet_source_decode_option_sub_func(UCharToStringMatch(str_vars, 1, match), line_num, result_text, buffer);
                        }
                        catch (EX_IA ia)
                        {
                            NetWorkError::handle_net_work_invalid_argument(line_num, result_text, buffer);
                            return false;
                        }
                        catch (EX_E e)
                        {
                            NetWorkError::handle_net_work_exception(line_num, result_text, buffer, "NewPacketSourceDecodeOption");
                            return false;
                        }
                    }

                    NetWorkError::handle_net_work_call_error(line_num, result_text, buffer, "NewPacketSourceDecodeOption");
                    return false;
                }

                /**
                 *
                 * @brief NewPacketSourceDecodeOptionByte
                 *
                 * @param ethernet
                 * @param IPv4
                 * @param UDP
                 * @param message
                 *
                 */
                inline bool handle_new_packet_source_decode_option_byte(const std::string &line,
                                                                        int line_num,
                                                                        std::string &result_text,
                                                                        Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                                        bool is_imported,
                                                                        const std::map<std::string, std::string> &str_vars)
                {
                    if (!is_imported)
                    {
                        ImportError::is_net_imported(line_num, result_text, buffer, is_imported, "NewPacketSourceDecodeOptionByte()");
                        return false;
                    }

                    static const std::regex new_packet_source_decode_option_byte_re("NewPacketSourceDecodeOptionByte\\(\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\);");
                    std::smatch match;

                    if (std::regex_search(line, match, new_packet_source_decode_option_byte_re))
                    {
                        try
                        {
                            return handle_new_packet_source_decode_option_byte_sub_func(UCharToStringMatch(str_vars, 1, match), UCharToStringMatch(str_vars, 2, match), UCharToStringMatch(str_vars, 3, match), UCharToStringMatch(str_vars, 4, match), line_num, result_text, buffer);
                        }
                        catch (EX_IA ia)
                        {
                            NetWorkError::handle_net_work_invalid_argument(line_num, result_text, buffer);
                            return false;
                        }
                        catch (EX_E e)
                        {
                            NetWorkError::handle_net_work_exception(line_num, result_text, buffer, "NewPacketSourceDecodeOptionByte");
                            return false;
                        }
                    }

                    NetWorkError::handle_net_work_call_error(line_num, result_text, buffer, "NewPacketSourceDecodeOptionByte");
                    return false;
                }

                /**
                 * 
                 * @brief NewPacketSourceDecodeOptionZeroAllocation function
                 * 
                 */
                inline bool handle_new_packet_source_decode_option_zero_allocation(const std::string &line,
                                                                                   int line_num,
                                                                                   std::string &result_text,
                                                                                   Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                                                   bool is_imported)
                {
                    if (!is_imported)
                    {
                        ImportError::is_net_imported(line_num, result_text, buffer, is_imported, "NewPacketSourceDecodeOptionZeroAllocation()");
                        return false;
                    }

                    static const std::regex new_packet_source_decode_option_zero_allocation_re("NewPacketSourceDecodeOptionZeroAllocation\\(\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\)");
                    std::smatch match;

                    if (std::regex_search(line, match, new_packet_source_decode_option_zero_allocation_re))
                    {
                        try
                        {
                            int deviceCode = std::stoi(match[1]);
                            int snapLen = std::stoi(match[2]);
                            int boolean = std::stoi(match[3]);
                            int timeOut = std::stoi(match[4]);

                            bool _boolean;
                            if (boolean == 0)
                            {
                                _boolean = false;
                            }
                            else if (boolean == 1)
                            {
                                _boolean = true;
                            }
                            else
                            {
                                return false;
                            }

                            return handle_new_packet_source_decode_option_zero_allocation_sub_func(deviceCode, snapLen, _boolean, timeOut, line_num, result_text, buffer);
                        }
                        catch(EX_IA ia)
                        {
                            NetWorkError::handle_net_work_invalid_argument(line_num, result_text, buffer);
                            return false;
                        }
                        catch (EX_E e)
                        {
                            NetWorkError::handle_net_work_exception(line_num, result_text, buffer, "NewPacketSourceDecodeOptionZeroAllocation");
                            return false;
                        }
                    }

                    NetWorkError::handle_net_work_call_error(line_num, result_text, buffer, "NewPacketSourceDecodeOptionZeroAllocation");
                    return false;
                }

                /**
                 * 
                 * @brief NewPacketSourcePacket function.
                 * 
                 */
                inline bool handle_new_packet_source_packet(const std::string &line,
                                                            int line_num,
                                                            std::string &result_text,
                                                            Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                            bool is_imported)
                {
                    if (!is_imported)
                    {
                        ImportError::is_net_imported(line_num, result_text, buffer, is_imported, "NewPacketSourcePacket()");
                        return false;
                    }

                    static const std::regex new_packet_source_packet_re("NewPacketSourcePacket\\(\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\);");
                    std::smatch match;

                    if (std::regex_search(line, match, new_packet_source_packet_re))
                    {
                        try
                        {
                            int deviceCode = std::stoi(match[1]);
                            int snapLen = std::stoi(match[2]);
                            int boolean = std::stoi(match[3]);
                            int timeOut = std::stoi(match[4]);

                            bool _boolean;
                            if (boolean == 0)
                            {
                                _boolean = false;
                            }
                            else if (boolean == 1)
                            {
                                _boolean = true;
                            }
                            else
                            {
                                return false;
                            }

                            return handle_new_packet_source_packet_sub_func(deviceCode, snapLen, _boolean, timeOut, line_num, result_text, buffer);
                        }
                        catch (EX_IA ia)
                        {
                            NetWorkError::handle_net_work_invalid_argument(line_num, result_text, buffer);
                            return false;
                        }
                        catch (EX_E e)
                        {
                            NetWorkError::handle_net_work_exception(line_num, result_text, buffer, "NewPacketSourcePacket");
                            return false;
                        }
                    }
                    
                    NetWorkError::handle_net_work_call_error(line_num, result_text, buffer, "NewPacketSourcePacket");
                    return false;
                }

                /**
                 * 
                 * @brief PacketSourceNextPacketDetail function
                 * 
                 */
                inline bool handle_packet_source_next_packet_detail(const std::string &line,
                                                                    int line_num,
                                                                    std::string &result_text,
                                                                    Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                                    bool is_imported)
                {
                    if (!is_imported)
                    {
                        ImportError::is_net_imported(line_num, result_text, buffer, is_imported, "PacketSourceNextPacketDetail()");
                        return false;
                    }

                    static const std::regex packet_source_next_packet_detail_re("PacketSourceNextPacketDetail\\(\\);");
                    std::smatch match;

                    if (std::regex_search(line, match, packet_source_next_packet_detail_re))
                    {
                        try
                        {
                            return handle_packet_source_next_packet_detail_sub_func(line_num, result_text, buffer);
                        }
                        catch (EX_IA ia)
                        {
                            NetWorkError::handle_net_work_invalid_argument(line_num, result_text, buffer);
                            return false;
                        }
                        catch (EX_E e)
                        {
                            NetWorkError::handle_net_work_exception(line_num, result_text, buffer, "PacketSourceNextPacketDetail");
                            return false;
                        }
                    }

                    NetWorkError::handle_net_work_call_error(line_num, result_text, buffer, "PacketSourceNextPacketDetail");
                    return false;
                }
            }

            namespace PacketAnalizer
            {
                /**
                 * 
                 * @brief PacketSourceNextPacket function.
                 * 
                 */
                inline bool handle_packet_source_next_packet(const std::string &line,
                                                             int line_num,
                                                             std::string &result_text,
                                                             Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                             bool is_imported,
                                                             const std::map<std::string, std::string> &str_vars)
                {
                    if (!is_imported)
                    {
                        ImportError::is_net_imported(line_num, result_text, buffer, is_imported, "PacketSourceNextPacket()");
                        return false;
                    }

                    static const std::regex packet_source_next_packet_re("PacketSourceNextPacket\\(\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\);");
                    std::smatch match;

                    if (std::regex_search(line, match, packet_source_next_packet_re))
                    {
                        try
                        {
                            int count1 = std::stoi(match[2]);
                            int count2 = std::stoi(match[3]);
                            int maxLen1 = std::stoi(match[4]);
                            int maxLen2 = std::stoi(match[5]);

                            return handle_packet_source_next_packet_sub_func(UCharToStringMatch(str_vars, 1, match), count1, count2, maxLen1, maxLen2, line_num, result_text, buffer);
                        }
                        catch (EX_IA ia)
                        {
                            NetWorkError::handle_net_work_invalid_argument(line_num, result_text, buffer);
                            return false;
                        }
                        catch (EX_E e)
                        {
                            NetWorkError::handle_net_work_exception(line_num, result_text, buffer, "PacketSourceNextPacket");
                            return false;
                        }
                    }

                    NetWorkError::handle_net_work_call_error(line_num, result_text, buffer, "PacketSourceNextPacket");
                    return false;
                }

                /**
                 * 
                 * @brief PacketNetworkLayerInspect function
                 * 
                 */
                inline bool handle_packet_network_layer_inspect(const std::string &line,
                                                                int line_num,
                                                                std::string &result_text,
                                                                Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                                bool is_imported)
                {
                    if (!is_imported)
                    {
                        ImportError::is_net_imported(line_num, result_text, buffer, is_imported, "PacketNetworkLayerInspect()");
                        return false;
                    }

                    static const std::regex packet_network_layer_inspect_re("PacketNetworkLayerInspect\\(\\);");
                    std::smatch match;

                    if (std::regex_search(line, match, packet_network_layer_inspect_re))
                    {
                        try
                        {
                            return handle_packet_network_layer_inspect_sub_func(line_num, result_text, buffer);
                        }
                        catch (EX_IA ia)
                        {
                            NetWorkError::handle_net_work_invalid_argument(line_num, result_text, buffer);
                            return false;
                        }
                        catch (EX_E e)
                        {
                            NetWorkError::handle_net_work_exception(line_num, result_text, buffer, "PacketNetworkLayerInspect");
                            return false;
                        }
                    }

                    NetWorkError::handle_net_work_call_error(line_num, result_text, buffer, "PacketNetworkLayerInspect");
                    return false;
                }

                /**
                 * 
                 * @brief PacketTransportInspectC function
                 * 
                 */
                inline bool handle_packet_transport_inspect_c(const std::string &line,
                                                              int line_num,
                                                              std::string &result_text,
                                                              Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                              bool is_imported)
                {
                    if (!is_imported)
                    {
                        ImportError::is_net_imported(line_num, result_text, buffer, is_imported, "PacketTransportInspectC()");
                        return false;
                    }

                    static const std::regex packet_transport_inspect_c_re("PacketTransportInspectC\\(\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\);");
                    std::smatch match;

                    if (std::regex_search(line, match, packet_transport_inspect_c_re))
                    {
                        try
                        {
                            uint8_t data = std::stoi(match[1]);
                            int length = std::stoi(match[2]);
                            int linkType = std::stoi(match[3]);

                            return handle_packet_transport_inspect_c_sub_func(&data, length, linkType, line_num, result_text, buffer);
                        }
                        catch (EX_IA ia)
                        {
                            NetWorkError::handle_net_work_invalid_argument(line_num, result_text, buffer);
                            return false;
                        }
                        catch (EX_E e)
                        {
                            NetWorkError::handle_net_work_exception(line_num, result_text, buffer, "PacketTransportInspectC");
                            return false;
                        }
                    }

                    NetWorkError::handle_net_work_call_error(line_num, result_text, buffer, "PacketTransportInspectC");
                    return false;
                }

                /**
                 * 
                 * @brief PacketAppInspectApplicationC function
                 * 
                 */
                inline bool handle_packet_app_inspect_application_c(const std::string &line,
                                                                    int line_num,
                                                                    std::string &result_text,
                                                                    Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                                    bool is_imported)
                {
                    if (!is_imported)
                    {
                        ImportError::is_net_imported(line_num, result_text, buffer, is_imported, "PacketAppInspectApplicationC()");
                        return false;
                    }

                    static const std::regex packet_app_inspect_application_c_re("PacketAppInspectApplicationC\\(\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\);");
                    std::smatch match;

                    if (std::regex_search(line, match, packet_app_inspect_application_c_re))
                    {
                        try
                        {
                            uint8_t data = std::stoi(match[1]);
                            int length = std::stoi(match[2]);
                            int linkType = std::stoi(match[3]);

                            return handle_packet_app_inspect_application_c_sub_func(&data, length, linkType, line_num, result_text, buffer);
                        }
                        catch (EX_IA ia)
                        {
                            NetWorkError::handle_net_work_invalid_argument(line_num, result_text, buffer);
                            return false;
                        }
                        catch (EX_E e)
                        {
                            NetWorkError::handle_net_work_exception(line_num, result_text, buffer, "PacketAppInspectApplicationC");
                            return false;
                        }
                    }

                    NetWorkError::handle_net_work_call_error(line_num, result_text, buffer, "PacketAppInspectApplicationC");
                    return false;
                }

                /**
                 * 
                 * @brief PacketDataInspectPacketDataC function.
                 * 
                 */
                inline bool handle_packet_data_inspect_packet_data_c(const std::string &line,
                                                                     int line_num,
                                                                     std::string &result_text,
                                                                     Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                                     bool is_imported)
                {
                    if (!is_imported)
                    {
                        ImportError::is_net_imported(line_num, result_text, buffer, is_imported, "PacketDataInspectPacketDataC()");
                        return false;
                    }

                    static const std::regex packet_data_inspect_packet_data_re("PacketDataInspectPacketDataC\\(\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\);");
                    std::smatch match;

                    if (std::regex_search(line, match, packet_data_inspect_packet_data_re))
                    {
                        try
                        {
                            uint8_t data = std::stoi(match[1]);
                            int length = std::stoi(match[2]);
                            int linkType = std::stoi(match[3]);

                            return handle_packet_data_inspect_packet_data_c_sub_func(&data, length, linkType, line_num, result_text, buffer);
                        }
                        catch (EX_IA ia)
                        {
                            NetWorkError::handle_net_work_invalid_argument(line_num, result_text, buffer);
                            return false;
                        }
                        catch (EX_E e)
                        {
                            NetWorkError::handle_net_work_exception(line_num, result_text, buffer, "PacketDataInspectPacketDataC");
                            return false;
                        }
                    }

                    NetWorkError::handle_net_work_call_error(line_num, result_text, buffer, "PacketDataInspectPacketDataC");
                    return false;
                }
            }

            namespace SendORCreate
            {
                /**
                 * 
                 * @brief PacketNewSerializeBufferBuildUDPPC function
                 * 
                 */
                inline bool handle_packet_new_serialize_buffer_build_udpp_c(const std::string &line,
                                                                            int line_num,
                                                                            std::string &result_text,
                                                                            Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                                            bool is_imported,
                                                                            const std::map<std::string, std::string> &str_vars)
                {
                    if (!is_imported)
                    {
                        ImportError::is_net_imported(line_num, result_text, buffer, is_imported, "PacketNewSerializeBufferBuildUDPPC()");
                        return false;
                    }

                    static const std::regex packet_new_serialize_buffer_build_udpp_c_re("PacketNewSerializeBufferBuildUDPPC\\(\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\);");
                    std::smatch match;

                    if (std::regex_search(line, match, packet_new_serialize_buffer_build_udpp_c_re))
                    {
                        try
                        {
                            uint16_t srcPort = std::stoi(match[1]);
                            uint16_t dstPort = std::stoi(match[2]);
                            int payLoadLen = std::stoi(match[4]);

                            return handle_packet_new_serialize_buffer_build_udpp_c_sub_func(&srcPort, &dstPort, UCharToStringMatch(str_vars, 3, match), payLoadLen, line_num, result_text, buffer);
                        }
                        catch (EX_IA ia)
                        {
                            NetWorkError::handle_net_work_invalid_argument(line_num, result_text, buffer);
                            return false;
                        }
                        catch (EX_E e)
                        {
                            NetWorkError::handle_net_work_exception(line_num, result_text, buffer, "PacketNewSerializeBufferBuildUDPPC");
                            return false;
                        }
                    }

                    NetWorkError::handle_net_work_call_error(line_num, result_text, buffer, "PacketNewSerializeBufferBuildUDPPC");
                    return false;
                }

                /**
                 * 
                 * @brief HandleWritePacketDataC function.
                 * 
                 */
                inline bool handle_handle_write_packet_data_c(const std::string &line,
                                                              int line_num,
                                                              std::string &result_text,
                                                              Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                              bool is_imported,
                                                              const std::map<std::string, std::string> &str_vars)
                {
                    if (!is_imported)
                    {
                        ImportError::is_net_imported(line_num, result_text, buffer, is_imported, "HandleWritePacketDataC()");
                        return false;
                    }

                    static const std::regex handle_write_packet_data_c_re("HandleWritePacketDataC\\(\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\);");
                    std::smatch match;

                    if (std::regex_search(line, match, handle_write_packet_data_c_re))
                    {
                        try
                        {
                            uint8_t data = std::stoi(match[2]);
                            int length = std::stoi(match[3]);

                            return handle_handle_write_packet_data_c_sub_func(UCharToStringMatch(str_vars, 1, match), &data, length, line_num, result_text, buffer);
                        }
                        catch (EX_IA ia)
                        {
                            NetWorkError::handle_net_work_invalid_argument(line_num, result_text, buffer);
                            return false;
                        }
                        catch (EX_E e)
                        {
                            NetWorkError::handle_net_work_exception(line_num, result_text, buffer, "HandleWritePacketDataC");
                            return false;
                        }
                    }

                    NetWorkError::handle_net_work_call_error(line_num, result_text, buffer, "HandleWritePacketDataC");
                    return false;
                }
            }

            /**
             *
             * @brief GetWiFiStats
             *
             * @param
             *
             */
            inline bool handle_get_wifi_stats(const std::string &line,
                                              int line_num,
                                              std::string &result_text,
                                              Glib::RefPtr<Gtk::TextBuffer> buffer,
                                              bool is_imported)
            {
                if (!is_imported)
                {
                    ImportError::is_net_imported(line_num, result_text, buffer, is_imported, "GetWiFiStats()");
                    return false;
                }

                static const std::regex get_wifi_stats_re(R"(\s*GetWiFiStats\s*\(\s*\)\s*;\s*)");
                if (!std::regex_match(line, get_wifi_stats_re))
                {
                    NetWorkError::handle_net_work_call_error(line_num, result_text, buffer, "GetWiFiStats");
                    return false;
                }

                WIFISTATS stats{};
                if (!handle_get_wifi_stats_sub_func(&stats, line_num, result_text, buffer))
                {
                    return false;
                }

                result_text += "Wi-Fi received bytes: " + std::to_string(stats.received) + "\n";
                result_text += "Wi-Fi sent bytes: " + std::to_string(stats.sent) + "\n";
                return true;
            }

            /**
             *
             * @brief GetWiFiPacket function
             *
             */
            inline bool handle_get_wifi_packet(const std::string &line,
                                               int line_num,
                                               std::string &result_text,
                                               Glib::RefPtr<Gtk::TextBuffer> buffer,
                                               bool is_imported)
            {
                if (!is_imported)
                {
                    ImportError::is_net_imported(line_num, result_text, buffer, is_imported, "GetWiFiPacket()");
                    return false;
                }

                static const std::regex get_wifi_packet_re(R"(\s*GetWiFiPacket\s*\(\s*\)\s*;\s*)");
                if (std::regex_match(line, get_wifi_packet_re))
                {
                    try
                    {
                        WIFIPACKET packet{};
                        return handle_get_wifi_packet_sub_func(&packet, line_num, result_text, buffer);
                    }
                    catch (EX_IA ia)
                    {
                        NetWorkError::handle_net_work_invalid_argument(line_num, result_text, buffer);
                        return false;
                    }
                    catch (EX_E e)
                    {
                        NetWorkError::handle_net_work_exception(line_num, result_text, buffer, "GetWiFiPacket");
                        return false;
                    }
                }

                NetWorkError::handle_net_work_call_error(line_num, result_text, buffer, "GetWiFiPacket");
                return false;
            }

            /**
             *
             * @brief StartWiFiCapture
             *
             */
            inline bool handle_start_wifi_capture(const std::string &line,
                                                  int line_num,
                                                  std::string &result_text,
                                                  Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                  bool is_imported,
                                                  const std::map<std::string, std::string> &str_vars)
            {
                if (!is_imported)
                {
                    ImportError::is_net_imported(line_num, result_text, buffer, is_imported, "StartWiFiCapture()");
                    return false;
                }

                static const std::regex start_wifi_capture_re("StartWiFiCapture\\(\\s*([^;]+)\\s*\\);");
                std::smatch match;

                if (std::regex_search(line, match, start_wifi_capture_re))
                {
                    try
                    {
                        return handle_start_wifi_capture_sub_func(UCharToStringMatch(str_vars, 1, match), line_num, result_text, buffer);
                    }
                    catch (EX_IA ia)
                    {
                        NetWorkError::handle_net_work_invalid_argument(line_num, result_text, buffer);
                        return false;
                    }
                    catch (EX_E e)
                    {
                        NetWorkError::handle_net_work_exception(line_num, result_text, buffer, "StartWiFiCapture");
                        return false;
                    }
                }

                NetWorkError::handle_net_work_call_error(line_num, result_text, buffer, "StartWiFiCapture");
                return false;
            }

            /**
             *
             * @brief StopWiFiCapture
             *
             */
            inline bool handle_stop_wifi_capture(const std::string &line,
                                                 int line_num,
                                                 std::string &result_text,
                                                 Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                 bool is_imported)
            {
                if (!is_imported)
                {
                    ImportError::is_net_imported(line_num, result_text, buffer, is_imported, "StopWiFiCapture()");
                    return false;
                }

                static const std::regex stop_wifi_capture_re("StopWiFiCapture\\(\\);");
                std::smatch match;

                if (std::regex_search(line, match, stop_wifi_capture_re))
                {
                    try
                    {
                        return handle_stop_wifi_capture_sub_func(line_num, result_text, buffer);
                    }
                    catch (EX_IA ia)
                    {
                        NetWorkError::handle_net_work_invalid_argument(line_num, result_text, buffer);
                        return false;
                    }
                    catch (EX_E e)
                    {
                        NetWorkError::handle_net_work_exception(line_num, result_text, buffer, "StopWiFiCapture");
                        return false;
                    }
                }

                NetWorkError::handle_net_work_call_error(line_num, result_text, buffer, "StopWiFiCapture");
                return false;
            }
        }

        namespace Test
        {
            /**
             *
             * @brief NewTLSServer function
             *
             * @param message
             *
             */
            inline bool handle_new_tls_server(const std::string &line,
                                              int line_num,
                                              std::string &result_text,
                                              Glib::RefPtr<Gtk::TextBuffer> buffer,
                                              bool is_imported,
                                              const std::map<std::string, std::string> &str_vars)
            {
                if (!is_imported)
                {
                    ImportError::is_net_imported(line_num, result_text, buffer, is_imported, "NewTLSServer()");
                    return false;
                }

                static const std::regex new_tls_server_re("NewTLSServer\\(\\s*([^;]+)\\s*\\);");
                std::smatch match;

                if (std::regex_search(line, match, new_tls_server_re))
                {
                    try
                    {
                        return handle_new_tls_server_sub_func(UCharToStringMatch(str_vars, 1, match), line_num, result_text, buffer);
                    }
                    catch (EX_IA ia)
                    {
                        NetWorkError::handle_net_work_invalid_argument(line_num, result_text, buffer);
                        return false;
                    }
                    catch (EX_E e)
                    {
                        NetWorkError::handle_net_work_exception(line_num, result_text, buffer, "NewTLSServer");
                        return false;
                    }
                }

                NetWorkError::handle_net_work_call_error(line_num, result_text, buffer, "NewTLSServer");
                return false;
            }

            /**
             *
             * @brief ResponseRecorder function
             *
             * @param method
             * @param url
             * @param contentType
             *
             */
            inline bool handle_response_recorder(const std::string &line,
                                                 int line_num,
                                                 std::string &result_text,
                                                 Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                 bool is_imported,
                                                 const std::map<std::string, std::string> &str_vars)
            {
                if (!is_imported)
                {
                    ImportError::is_net_imported(line_num, result_text, buffer, is_imported, "ResponseRecorder()");
                    return false;
                }

                static const std::regex response_recorder_re("ResponseRecorder\\(\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\);");
                std::smatch match;

                if (std::regex_search(line, match, response_recorder_re))
                {
                    try
                    {
                        return handle_response_recorder_sub_func(UCharToStringMatch(str_vars, 1, match), UCharToStringMatch(str_vars, 2, match), UCharToStringMatch(str_vars, 3, match), line_num, result_text, buffer);
                    }
                    catch (EX_IA ia)
                    {
                        NetWorkError::handle_net_work_invalid_argument(line_num, result_text, buffer);
                        return false;
                    }
                    catch (EX_E e)
                    {
                        NetWorkError::handle_net_work_exception(line_num, result_text, buffer, "ResponseRecorder");
                        return false;
                    }
                }

                NetWorkError::handle_net_work_call_error(line_num, result_text, buffer, "ResponseRecorder");
                return false;
            }
        }

        namespace Cookie
        {
            /**
             *
             * @brief CookieNew function
             *
             * @param cookieName
             * @param value1
             * @param value2
             *
             */
            inline bool handle_cookie_new(const std::string &line,
                                          int line_num,
                                          std::string &result_text,
                                          Glib::RefPtr<Gtk::TextBuffer> buffer,
                                          bool is_imported,
                                          const std::map<std::string, std::string> &str_vars)
            {
                if (!is_imported)
                {
                    ImportError::is_net_imported(line_num, result_text, buffer, is_imported, "CookieNew()");
                    return false;
                }

                static const std::regex cookie_new_re("CookieNew\\(\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\);");
                std::smatch match;

                if (std::regex_search(line, match, cookie_new_re))
                {
                    try
                    {
                        return handle_cookie_new_sub_func(UCharToStringMatch(str_vars, 1, match), UCharToStringMatch(str_vars, 2, match), UCharToStringMatch(str_vars, 3, match), line_num, result_text, buffer);
                    }
                    catch (EX_IA ia)
                    {
                        NetWorkError::handle_net_work_invalid_argument(line_num, result_text, buffer);
                        return false;
                    }
                    catch (EX_E e)
                    {
                        NetWorkError::handle_net_work_exception(line_num, result_text, buffer, "CookieNew");
                        return false;
                    }
                }

                NetWorkError::handle_net_work_call_error(line_num, result_text, buffer, "CookieNew");
                return false;
            }
        }

        namespace HTTPTrace
        {
            /**
             *
             * @brief GetHTTPConnectionTrace function
             *
             * @param method
             * @param url
             *
             */
            inline bool handle_get_http_connection_trace(const std::string &line,
                                                         int line_num,
                                                         std::string &result_text,
                                                         Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                         bool is_imported,
                                                         const std::map<std::string, std::string> &str_vars)
            {
                if (!is_imported)
                {
                    ImportError::is_net_imported(line_num, result_text, buffer, is_imported, "GetHTTPConnectionTrace()");
                    return false;
                }

                static const std::regex get_http_connection_trace_re("GetHTTPConnectionTrace\\(\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\);");
                std::smatch match;

                if (std::regex_search(line, match, get_http_connection_trace_re))
                {
                    try
                    {
                        return handle_get_http_connection_trace_sub_func(UCharToStringMatch(str_vars, 1, match), UCharToStringMatch(str_vars, 2, match), line_num, result_text, buffer);
                    }
                    catch (EX_IA ia)
                    {
                        NetWorkError::handle_net_work_invalid_argument(line_num, result_text, buffer);
                        return false;
                    }
                    catch (EX_E e)
                    {
                        NetWorkError::handle_net_work_exception(line_num, result_text, buffer, "GetHTTPConnectionTrace");
                        return false;
                    }
                }

                NetWorkError::handle_net_work_call_error(line_num, result_text, buffer, "GetHTTPConnectionTrace");
                return false;
            }

            /**
             *
             * @brief WithClientTrace function
             *
             * @param method
             * @param url
             *
             */
            inline bool handle_with_client_trace(const std::string &line,
                                                 int line_num,
                                                 std::string &result_text,
                                                 Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                 bool is_imported,
                                                 const std::map<std::string, std::string> &str_vars)
            {
                if (!is_imported)
                {
                    ImportError::is_net_imported(line_num, result_text, buffer, is_imported, "WithClientTrace()");
                    return false;
                }

                static const std::regex with_client_trace_re("WithClientTrace\\(\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\);");
                std::smatch match;

                if (std::regex_search(line, match, with_client_trace_re))
                {
                    try
                    {
                        return handle_with_client_trace_sub_func(UCharToStringMatch(str_vars, 1, match), UCharToStringMatch(str_vars, 2, match), line_num, result_text, buffer);
                    }
                    catch (EX_IA ia)
                    {
                        NetWorkError::handle_net_work_invalid_argument(line_num, result_text, buffer);
                        return false;
                    }
                    catch (EX_E e)
                    {
                        NetWorkError::handle_net_work_exception(line_num, result_text, buffer, "WithClientTrace");
                        return false;
                    }
                }

                NetWorkError::handle_net_work_call_error(line_num, result_text, buffer, "WithClientTrace");
                return false;
            }
        }

        namespace HTTPUtility
        {
            /**
             *
             * @brief DumpRequest function
             *
             * @param method
             * @param hostName
             *
             */
            inline bool handle_dump_request(const std::string &line,
                                            int line_num,
                                            std::string &result_text,
                                            Glib::RefPtr<Gtk::TextBuffer> buffer,
                                            bool is_imported,
                                            const std::map<std::string, std::string> &str_vars)
            {
                if (!is_imported)
                {
                    ImportError::is_net_imported(line_num, result_text, buffer, is_imported, "DumpRequest()");
                    return false;
                }

                static const std::regex dump_request_re("DumpRequest\\(\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\);");
                std::smatch match;

                if (std::regex_search(line, match, dump_request_re))
                {
                    try
                    {
                        return handle_dump_request_sub_func(UCharToStringMatch(str_vars, 1, match), UCharToStringMatch(str_vars, 2, match), line_num, result_text, buffer);
                    }
                    catch (EX_IA ia)
                    {
                        NetWorkError::handle_net_work_invalid_argument(line_num, result_text, buffer);
                        return false;
                    }
                    catch (EX_E e)
                    {
                        NetWorkError::handle_net_work_exception(line_num, result_text, buffer, "DumpRequest");
                        return false;
                    }
                }

                NetWorkError::handle_net_work_call_error(line_num, result_text, buffer, "DumpRequest");
                return false;
            }

            /**
             *
             * @brief DumpRequestOut function
             *
             * @param method
             * @param url
             *
             */
            inline bool handle_dump_request_out(const std::string &line,
                                                int line_num,
                                                std::string &result_text,
                                                Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                bool is_imported,
                                                const std::map<std::string, std::string> &str_vars)
            {
                if (!is_imported)
                {
                    ImportError::is_net_imported(line_num, result_text, buffer, is_imported, "DumpRequestOut()");
                    return false;
                }

                static const std::regex dump_request_out_re("DumpRequestOut\\(\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\)");
                std::smatch match;

                if (std::regex_search(line, match, dump_request_out_re))
                {
                    try
                    {
                        return handle_dump_request_out_sub_func(UCharToStringMatch(str_vars, 1, match), UCharToStringMatch(str_vars, 2, match), line_num, result_text, buffer);
                    }
                    catch (EX_IA ia)
                    {
                        NetWorkError::handle_net_work_invalid_argument(line_num, result_text, buffer);
                        return false;
                    }
                    catch (EX_E e)
                    {
                        NetWorkError::handle_net_work_exception(line_num, result_text, buffer, "DumpRequestOut");
                        return false;
                    }
                }

                NetWorkError::handle_net_work_call_error(line_num, result_text, buffer, "DumpRequestOut");
                return false;
            }

            /**
             *
             * @brief DumpResponse function
             *
             */
            inline bool handle_dump_response(const std::string &line,
                                             int line_num,
                                             std::string &result_text,
                                             Glib::RefPtr<Gtk::TextBuffer> buffer,
                                             bool is_imported)
            {
                if (!is_imported)
                {
                    ImportError::is_net_imported(line_num, result_text, buffer, is_imported, "DumpResponse()");
                    return false;
                }

                static const std::regex dump_response_re("DumpResponse\\(\\);");
                std::smatch match;

                if (std::regex_search(line, match, dump_response_re))
                {
                    try
                    {
                        return handle_dump_response_sub_func(line_num, result_text, buffer);
                    }
                    catch (EX_IA ia)
                    {
                        NetWorkError::handle_net_work_invalid_argument(line_num, result_text, buffer);
                        return false;
                    }
                    catch (EX_E e)
                    {
                        NetWorkError::handle_net_work_exception(line_num, result_text, buffer, "DumpResponse");
                        return false;
                    }
                }

                NetWorkError::handle_net_work_call_error(line_num, result_text, buffer, "DumpResponse");
                return false;
            }

            /**
             *
             * @brief ReverseProxy function
             *
             */
            inline bool handle_reverse_proxy(const std::string &line,
                                             int line_num,
                                             std::string &result_text,
                                             Glib::RefPtr<Gtk::TextBuffer> buffer,
                                             bool is_imported)
            {
                if (!is_imported)
                {
                    ImportError::is_net_imported(line_num, result_text, buffer, is_imported, "ReverseProxy()");
                    return false;
                }

                static const std::regex reverse_proxy_re("ReverseProxy\\(\\);");
                std::smatch match;

                if (std::regex_search(line, match, reverse_proxy_re))
                {
                    try
                    {
                        return handle_reverse_proxy_sub_func(line_num, result_text, buffer);
                    }
                    catch (EX_IA ia)
                    {
                        NetWorkError::handle_net_work_invalid_argument(line_num, result_text, buffer);
                        return false;
                    }
                    catch (EX_E e)
                    {
                        NetWorkError::handle_net_work_exception(line_num, result_text, buffer, "ReverseProxy");
                        return false;
                    }
                }

                NetWorkError::handle_net_work_call_error(line_num, result_text, buffer, "ReverseProxy");
                return false;
            }

            /**
             *
             * @brief NewChunkedReader function
             *
             * @param data
             * @param length
             * @param outLen
             *
             */
            inline bool handle_new_chunked_reader(const std::string &line,
                                                  int line_num,
                                                  std::string &result_text,
                                                  Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                  bool is_imported)
            {
                if (!is_imported)
                {
                    ImportError::is_net_imported(line_num, result_text, buffer, is_imported, "NewChunkedReader()");
                    return false;
                }

                static const std::regex new_chunked_reader_re("NewChunkedReader\\(\\)");
                std::smatch match;

                if (std::regex_search(line, match, new_chunked_reader_re))
                {
                    try
                    {
                        char chunked_data[] = "\x34\x0d\x0a"
                                              "Wiki"
                                              "\x0d\x0a"
                                              "\x35\x0d\x0a"
                                              "pedia"
                                              "\x0d\x0a"
                                              "\x30\x0d\x0a\x0d\x0a";
                        int input_len = sizeof(chunked_data) - 1;
                        int out_len = 0;

                        char *decoded = handle_new_chunked_reader_sub_func(chunked_data, input_len, &out_len, line_num, result_text, buffer);

                        if (decoded != NULL && out_len > 0)
                        {
                            result_text += "Success";
                            free(decoded);
                        }
                        else
                        {
                            result_text += "Failed to decode chunked data.\n";
                        }

                        return false;
                    }
                    catch (EX_IA ia)
                    {
                        NetWorkError::handle_net_work_invalid_argument(line_num, result_text, buffer);
                        return false;
                    }
                    catch (EX_E e)
                    {
                        NetWorkError::handle_net_work_exception(line_num, result_text, buffer, "NewChunkedReader");
                        return false;
                    }
                }

                NetWorkError::handle_net_work_call_error(line_num, result_text, buffer, "NewChunkedReader");
                return false;
            }

            /**
             *
             * @brief NewChunkedWriter
             *
             * @param message
             *
             */
            inline bool handle_new_chunked_writer(const std::string &line,
                                                  int line_num,
                                                  std::string &result_text,
                                                  Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                  bool is_imported,
                                                  const std::map<std::string, std::string> &str_vars)
            {
                if (!is_imported)
                {
                    ImportError::is_net_imported(line_num, result_text, buffer, is_imported, "NewChunkedWriter()");
                    return false;
                }

                static const std::regex new_chunked_writer_re("NewChunkedWriter\\(\\s*([^;]+)\\s*\\);");
                std::smatch match;

                if (std::regex_search(line, match, new_chunked_writer_re))
                {
                    try
                    {
                        return handle_new_chunked_writer_sub_func(UCharToStringMatch(str_vars, 1, match), line_num, result_text, buffer);
                    }
                    catch (EX_IA ia)
                    {
                        NetWorkError::handle_net_work_invalid_argument(line_num, result_text, buffer);
                        return false;
                    }
                    catch (EX_E e)
                    {
                        NetWorkError::handle_net_work_exception(line_num, result_text, buffer, "NewChunkedWriter");
                        return false;
                    }
                }

                NetWorkError::handle_net_work_call_error(line_num, result_text, buffer, "NewChunkedWriter");
                return false;
            }
        }

        namespace ServerControl
        {
            /**
             *
             * @brief CreateServerGo function
             *
             * @param port
             *
             */
            inline bool handle_create_server_go(const std::string &line,
                                                int line_num,
                                                std::string &result_text,
                                                Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                bool is_imported)
            {
                if (!is_imported)
                {
                    ImportError::is_net_imported(line_num, result_text, buffer, is_imported, "CreateServerGo()");
                    return false;
                }

                static const std::regex create_server_go_re("CreateServerGo\\(\\s*([a-zA-Z][a-zA-Z0-9_]*)\\);");
                std::smatch match;

                if (std::regex_search(line, match, create_server_go_re))
                {
                    try
                    {
                        std::string port = match[1].str();
                        WRITABLE writable(port.begin(), port.end());
                        writable.push_back('\0');

                        return handle_create_server_go_sub_func(writable.data(), line_num, result_text, buffer);
                    }
                    catch (EX_IA ia)
                    {
                        NetWorkError::handle_net_work_invalid_argument(line_num, result_text, buffer);
                        return false;
                    }
                    catch (EX_E e)
                    {
                        NetWorkError::handle_net_work_exception(line_num, result_text, buffer, "CreateServerGo");
                        return false;
                    }
                }

                NetWorkError::handle_net_work_call_error(line_num, result_text, buffer, "CreateServerGo");
                return false;
            }

            /**
             *
             * @brief サーバにパスを登録する関数
             * @brief CreateServerGo関数と併用
             *
             * @param 第1引数 register path
             * @param 第2引数 show message
             *
             */
            inline bool handle_server_path_register_go(const std::string &line,
                                                       int line_num,
                                                       std::string &result_text,
                                                       Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                       bool is_imported,
                                                       const std::map<std::string, std::string> &str_vars)
            {
                if (!is_imported)
                {
                    ImportError::is_net_imported(line_num, result_text, buffer, is_imported, "ServerPathRegisterGo()");
                    return false;
                }

                static const std::regex server_path_register_go_re(
                    R"(ServerPathRegisterGo\s*\(\s*\*\s*([a-zA-Z_][a-zA-Z0-9_]*)\s*,\s*([a-zA-Z_][a-zA-Z0-9_]*)\s*\)\s*;)");
                std::smatch match;

                if (std::regex_match(line, match, server_path_register_go_re))
                {
                    try
                    {
                        return handle_server_path_register_go_sub_func(UCharToStringMatch(str_vars, 1, match), UCharToStringMatch(str_vars, 2, match), line_num, result_text, buffer);
                    }
                    catch (EX_IA ia)
                    {
                        NetWorkError::handle_net_work_invalid_argument(line_num, result_text, buffer);
                        return false;
                    }
                    catch (EX_E e)
                    {
                        NetWorkError::handle_net_work_exception(line_num, result_text, buffer, "ServerPathRegisterGo");
                        return false;
                    }
                }

                NetWorkError::handle_net_work_call_error(line_num, result_text, buffer, "ServerPathRegisterGo");
                return false;
            }

            inline bool handle_create_server_and_msg_go(const std::string &line,
                                                        int line_num,
                                                        std::string &result_text,
                                                        Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                        bool is_imported,
                                                        const std::map<std::string, std::string> &str_vars)
            {
                if (!is_imported)
                {
                    ImportError::is_net_imported(line_num, result_text, buffer, is_imported, "CreateServerAndMsgGo()");
                    return false;
                }

                static const std::regex create_server_and_msg_go_re(R"(CreateServerAndMsgGo\s*\(\s*\*\s*([a-zA-Z_][a-zA-Z0-9_]*)\s*,\s*([a-zA-Z_][a-zA-Z0-9_]*)\s*\)\s*;)");
                std::smatch match;

                if (std::regex_search(line, match, create_server_and_msg_go_re))
                {
                    try
                    {
                        const std::string path_name = match[1].str();
                        const auto path = str_vars.find(path_name);
                        if (path == str_vars.end())
                        {
                            result_text += ErrorLogic::build_msg(line_num, "'" + path_name + "' is not a defined string variable.\n");
                            ErrorLogic::highlight_line(buffer, line_num);
                            return false;
                        }

                        const std::string message_name = match[2].str();
                        const auto message = str_vars.find(message_name);
                        if (message == str_vars.end())
                        {
                            result_text += ErrorLogic::build_msg(line_num, "'" + message_name + "' is not a defined string variable.\n");
                            ErrorLogic::highlight_line(buffer, line_num);
                            return false;
                        }

                        WRITABLE writable_path(path->second.begin(), path->second.end());
                        writable_path.push_back('\0');
                        WRITABLE writable_message(message->second.begin(), message->second.end());
                        writable_message.push_back('\0');

                        return handle_server_path_register_go_sub_func(writable_path.data(), writable_message.data(), line_num, result_text, buffer);
                    }
                    catch (EX_IA ia)
                    {
                        NetWorkError::handle_net_work_invalid_argument(line_num, result_text, buffer);
                        return false;
                    }
                    catch (EX_E e)
                    {
                        NetWorkError::handle_net_work_exception(line_num, result_text, buffer, "CreateServerAndMsgGo");
                        return false;
                    }
                }

                NetWorkError::handle_net_work_call_error(line_num, result_text, buffer, "CreateServerAndMsgGo");
                return false;
            }

            /**
             * @brief Redirect() function
             *
             * @param
             * @param
             * @param
             * @param
             *
             */
            inline bool handle_redirect(const std::string &line,
                                        int line_num,
                                        std::string &result_text,
                                        Glib::RefPtr<Gtk::TextBuffer> buffer,
                                        bool is_imported)
            {
                if (!is_imported)
                {
                    ImportError::is_windows_imported(line_num, result_text, buffer, is_imported, "RedirectGo()");
                    return false;
                }

                static const std::regex redirect_go_re("RedirectGo\\(\\);");
                std::smatch match;

                if (std::regex_search(line, match, redirect_go_re))
                {
                    try
                    {
                        // TODO:
                    }
                    catch (EX_IA ia)
                    {
                        NetWorkError::handle_net_work_invalid_argument(line_num, result_text, buffer);
                        return false;
                    }
                    catch (EX_E e)
                    {
                        NetWorkError::handle_net_work_exception(line_num, result_text, buffer, "RedirectGo");
                        return false;
                    }
                }

                NetWorkError::handle_net_work_call_error(line_num, result_text, buffer, "RedirectGo");
                return false;
            }

            /**
             * @brief ServeFileFs() function
             *
             * @param
             * @param
             * @param
             * @param
             *
             */
            inline bool handle_serve_file_fs(const std::string &line,
                                             int line_num,
                                             std::string &result_text,
                                             Glib::RefPtr<Gtk::TextBuffer> buffer,
                                             bool is_imported,
                                             const std::map<std::string, std::string> &str_vars)
            {
                if (!is_imported)
                {
                    ImportError::is_windows_imported(line_num, result_text, buffer, is_imported, "ServeFileFSGo()");
                    return false;
                }

                static const std::regex serve_file_fs_go_re("ServeFileFSGo\\(\\s*([^;]+)\\s*\\,\\s*([a-zA-Z][a-zA-Z0-9_]*)\\,\\s*([a-zA-Z][a-zA-Z0-9_]*)\\,\\s*([a-zA-Z][a-zA-Z0-9_]*)\\);");
                std::smatch match;

                if (std::regex_search(line, match, serve_file_fs_go_re))
                {
                    try
                    {
                        int port = std::stoi(match[1]);

                        return handle_serve_file_fs_sub_func(port, UCharToStringMatch(str_vars, 2, match), UCharToStringMatch(str_vars, 3, match), UCharToStringMatch(str_vars, 4, match), line_num, result_text, buffer);
                    }
                    catch (EX_IA ia)
                    {
                        NetWorkError::handle_net_work_invalid_argument(line_num, result_text, buffer);
                        return false;
                    }
                    catch (EX_E e)
                    {
                        NetWorkError::handle_net_work_exception(line_num, result_text, buffer, "ServeFileFSGo");
                        return false;
                    }
                }

                NetWorkError::handle_net_work_call_error(line_num, result_text, buffer, "ServeFileFSGo");
                return false;
            }

            /**
             *
             * @brief ServeTLS() function
             *
             * @param
             * @param
             * @param
             * @param
             * @param
             *
             */
            inline bool handle_serve_tls(const std::string &line,
                                         int line_num,
                                         std::string &result_text,
                                         Glib::RefPtr<Gtk::TextBuffer> buffer,
                                         bool is_imported,
                                         const std::map<std::string, std::string> &str_vars)
            {
                if (!is_imported)
                {
                    ImportError::is_net_imported(line_num, result_text, buffer, is_imported, "ServeTLS()");
                    return false;
                }

                static const std::regex serve_tls_re("ServeTLS\\(\\s*([^;]+)\\s*\\,\\s*([a-zA-Z][a-zA-Z0-9_]*)\\,\\s*([a-zA-Z][a-zA-Z0-9_]*)\\,\\s*([a-zA-Z][a-zA-Z0-9_]*)\\,\\s*([a-zA-Z][a-zA-Z0-9_]*)\\,\\s*([a-zA-Z][a-zA-Z0-9_]*)\\);");
                std::smatch match;

                if (std::regex_search(line, match, serve_tls_re))
                {
                    try
                    {
                        return handle_serve_tls_sub_func(NULL, NULL, NULL, NULL, NULL, NULL, NULL, result_text, NULL);
                    }
                    catch (EX_IA ia)
                    {
                        NetWorkError::handle_net_work_invalid_argument(line_num, result_text, buffer);
                        return false;
                    }
                    catch (EX_E e)
                    {
                        NetWorkError::handle_net_work_exception(line_num, result_text, buffer, "ServeTLS");
                        return false;
                    }
                }

                NetWorkError::handle_net_work_call_error(line_num, result_text, buffer, "ServeTLS");
                return false;
            }

            /**
             *
             * @brief GoDNS function
             *
             * @param
             * @param
             *
             */
            inline bool handle_go_dns(const std::string &line,
                                      int line_num,
                                      std::string &result_text,
                                      Glib::RefPtr<Gtk::TextBuffer> buffer,
                                      bool is_imported,
                                      const std::map<std::string, std::string> &str_vars)
            {
                if (!is_imported)
                {
                    ImportError::is_net_imported(line_num, result_text, buffer, is_imported, "GoDNS()");
                    return false;
                }

                static const std::regex go_dns_re("GoDNS\\(\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\);");
                std::smatch match;

                if (std::regex_search(line, match, go_dns_re))
                {
                    try
                    {
                        int timeoutMs = std::stoi(match[2]);

                        return handle_go_dns_sub_func(UCharToStringMatch(str_vars, 1, match), timeoutMs, line_num, result_text, buffer);
                    }
                    catch (EX_IA ia)
                    {
                        NetWorkError::handle_net_work_invalid_argument(line_num, result_text, buffer);
                        return false;
                    }
                    catch (EX_E e)
                    {
                        NetWorkError::handle_net_work_exception(line_num, result_text, buffer, "GoDNS");
                        return false;
                    }
                }

                NetWorkError::handle_net_work_call_error(line_num, result_text, buffer, "GoDNS");
                return false;
            }

            /**
             *
             * @brief CanonicalHeaderKey function
             *
             * @param rawKey
             *
             */
            inline bool handle_canonical_header_key(const std::string &line,
                                                    int line_num,
                                                    std::string &result_text,
                                                    Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                    bool is_imported,
                                                    const std::map<std::string, std::string> &str_vars)
            {
                if (!is_imported)
                {
                    ImportError::is_net_imported(line_num, result_text, buffer, is_imported, "CanonicalHeaderKey()");
                    return false;
                }

                static const std::regex canonical_header_key_re("CanonicalHeaderKey\\(\\s*([^;]+)\\s*\\);");
                std::smatch match;

                if (std::regex_search(line, match, canonical_header_key_re))
                {
                    try
                    {
                        return handle_canonical_header_key_sub_func(UCharToStringMatch(str_vars, 1, match), line_num, result_text, buffer);
                    }
                    catch (EX_IA ia)
                    {
                        NetWorkError::handle_net_work_invalid_argument(line_num, result_text, buffer);
                        return false;
                    }
                    catch (EX_E e)
                    {
                        NetWorkError::handle_net_work_exception(line_num, result_text, buffer, "CanonicalHeaderKey");
                        return false;
                    }
                }

                NetWorkError::handle_net_work_call_error(line_num, result_text, buffer, "CanonicalHeaderKey");
                return false;
            }

            /**
             *
             * @brief DetectContentType function
             *
             */
            inline bool handle_detect_content_type(const std::string &line,
                                                   int line_num,
                                                   std::string &result_text,
                                                   Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                   bool is_imported)
            {
                if (!is_imported)
                {
                    ImportError::is_net_imported(line_num, result_text, buffer, is_imported, "DetectContentType()");
                    return false;
                }

                static const std::regex detect_content_type_re("DetectContentType\\(\\);");
                std::smatch match;

                if (std::regex_search(line, match, detect_content_type_re))
                {
                    try
                    {
                        return handle_detect_content_type_sub_func(line_num, result_text, buffer);
                    }
                    catch (EX_IA ia)
                    {
                        NetWorkError::handle_net_work_invalid_argument(line_num, result_text, buffer);
                        return false;
                    }
                    catch (EX_E e)
                    {
                        NetWorkError::handle_net_work_exception(line_num, result_text, buffer, "DetectContentType");
                        return false;
                    }
                }

                NetWorkError::handle_net_work_call_error(line_num, result_text, buffer, "DetectContentType");
                return false;
            }

            /**
             *
             * DetectContentTypeSelect function
             *
             * @param data
             * @param length
             *
             */
            inline bool handle_detect_content_type_select(const std::string &line,
                                                          int line_num,
                                                          std::string &result_text,
                                                          Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                          bool is_imported,
                                                          const std::map<std::string, std::string> &str_vars,
                                                          const std::map<std::string, int> &int_vars)
            {
                if (!is_imported)
                {
                    ImportError::is_net_imported(line_num, result_text, buffer, is_imported, "DetectContentTypeSelect()");
                    return false;
                }

                static const std::regex detect_content_type_select_re(R"(^\s*DetectContentTypeSelect\s*\(\s*([a-zA-Z_][a-zA-Z0-9_]*)\s*,\s*([a-zA-Z_][a-zA-Z0-9_]*|-?[0-9]+)\s*\)\s*;\s*$)");
                std::smatch match;

                if (std::regex_match(line, match, detect_content_type_select_re))
                {
                    try
                    {
                        const std::string data_name = match[1].str();
                        const auto data = str_vars.find(data_name);
                        if (data == str_vars.end())
                        {
                            result_text += ErrorLogic::build_msg(line_num, "'" + data_name + "' is not a defined string variable.\n");
                            ErrorLogic::highlight_line(buffer, line_num);
                            return false;
                        }

                        const std::string length_value = match[2].str();
                        int length = 0;
                        const auto length_variable = int_vars.find(length_value);
                        if (length_variable != int_vars.end())
                        {
                            length = length_variable->second;
                        }
                        else
                        {
                            size_t parsed_length = 0;
                            length = std::stoi(length_value, &parsed_length);
                            if (parsed_length != length_value.size())
                            {
                                result_text += ErrorLogic::build_msg(line_num, "Invalid content length.\n");
                                ErrorLogic::highlight_line(buffer, line_num);
                                return false;
                            }
                        }

                        if (length < 0 || static_cast<size_t>(length) > data->second.size())
                        {
                            result_text += ErrorLogic::build_msg(line_num, "Content length must be between 0 and the data size.\n");
                            ErrorLogic::highlight_line(buffer, line_num);
                            return false;
                        }

                        WRITABLE writable_data(data->second.begin(), data->second.end());
                        writable_data.push_back('\0');
                        return handle_detect_content_type_select_sub_func(
                            writable_data.data(), length, line_num, result_text, buffer);
                    }
                    catch (EX_IA ia)
                    {
                        NetWorkError::handle_net_work_invalid_argument(line_num, result_text, buffer);
                        return false;
                    }
                    catch (EX_E e)
                    {
                        NetWorkError::handle_net_work_exception(line_num, result_text, buffer, "DetectContentTypeSelect");
                        return false;
                    }
                }

                NetWorkError::handle_net_work_call_error(line_num, result_text, buffer, "DetectContentTypeSelect");
                return false;
            }

            /**
             *
             * @brief Hijacker function
             *
             * @param port
             *
             */
            inline bool handle_hijacker(const std::string &line,
                                        int line_num,
                                        std::string &result_text,
                                        Glib::RefPtr<Gtk::TextBuffer> buffer,
                                        bool is_imported,
                                        const std::map<std::string, std::string> &str_vars)
            {
                if (!is_imported)
                {
                    ImportError::is_net_imported(line_num, result_text, buffer, is_imported, "Hijacker()");
                    return false;
                }

                static const std::regex hijacker_re("Hijacker\\(\\s*([^;]+)\\s*\\);");
                std::smatch match;

                if (std::regex_search(line, match, hijacker_re))
                {
                    try
                    {
                        return handle_hijacker_sub_func(UCharToStringMatch(str_vars, 1, match), line_num, result_text, buffer);
                    }
                    catch (EX_IA ia)
                    {
                        NetWorkError::handle_net_work_invalid_argument(line_num, result_text, buffer);
                        return false;
                    }
                    catch (EX_E e)
                    {
                        NetWorkError::handle_net_work_exception(line_num, result_text, buffer, "Hijacker");
                        return false;
                    }
                }

                NetWorkError::handle_net_work_call_error(line_num, result_text, buffer, "Hijacker");
                return false;
            }

            /**
             *
             * @brief ServerShutdown function
             *
             */
            inline bool handle_server_shutdown(const std::string &line,
                                               int line_num,
                                               std::string &result_text,
                                               Glib::RefPtr<Gtk::TextBuffer> buffer,
                                               bool is_imported)
            {
                if (!is_imported)
                {
                    ImportError::is_net_imported(line_num, result_text, buffer, is_imported, "ServerShutdown()");
                    return false;
                }

                static const std::regex server_shutdown_re("ServerShutdown\\(\\);");
                std::smatch match;

                if (std::regex_search(line, match, server_shutdown_re))
                {
                    try
                    {
                        return handle_server_shutdown_sub_func(line_num, result_text, buffer);
                    }
                    catch (EX_IA ia)
                    {
                        NetWorkError::handle_net_work_invalid_argument(line_num, result_text, buffer);
                        return false;
                    }
                    catch (EX_E e)
                    {
                        NetWorkError::handle_net_work_exception(line_num, result_text, buffer, "ServerShutdown");
                        return false;
                    }
                }

                NetWorkError::handle_net_work_call_error(line_num, result_text, buffer, "ServerShutdown");
            }

            /**
             *
             * @brief ProcessEnv function
             *
             * @param key
             * @param value
             *
             */
            inline bool handle_process_env(const std::string &line,
                                           int line_num,
                                           std::string &result_text,
                                           Glib::RefPtr<Gtk::TextBuffer> buffer,
                                           bool is_imported,
                                           const std::map<std::string, std::string> &str_vars)
            {
                if (!is_imported)
                {
                    ImportError::is_net_imported(line_num, result_text, buffer, is_imported, "ProcessEnv()");
                    return false;
                }

                static const std::regex process_env_re("ProcessEnv\\(\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\);");
                std::smatch match;

                if (std::regex_search(line, match, process_env_re))
                {
                    try
                    {
                        return handle_process_env_sub_func(UCharToStringMatch(str_vars, 1, match), UCharToStringMatch(str_vars, 2, match), line_num, result_text, buffer);
                    }
                    catch (EX_IA ia)
                    {
                        NetWorkError::handle_net_work_invalid_argument(line_num, result_text, buffer);
                        return false;
                    }
                    catch (EX_E e)
                    {
                        NetWorkError::handle_net_work_exception(line_num, result_text, buffer, "ProcessEnv");
                        return false;
                    }
                }

                NetWorkError::handle_net_work_call_error(line_num, result_text, buffer, "ProcessEnv");
                return false;
            }
        }

        inline bool handle_start_net_work(const std::string &line,
                                          int line_num,
                                          std::string &result_text,
                                          Glib::RefPtr<Gtk::TextBuffer> buffer,
                                          bool is_imported)
        {
            if (!is_imported)
            {
                ImportError::is_net_imported(line_num, result_text, buffer, is_imported, "StartNetwork()");
                return false;
            }

            static const std::regex start_net_work_re("StartNetwork\\(\\);");
            std::smatch match;

            if (std::regex_search(line, match, start_net_work_re))
            {
                try
                {
                    return handle_start_net_work_sub_func(line_num, result_text, buffer);
                }
                catch (EX_IA ia)
                {
                    NetWorkError::handle_net_work_invalid_argument(line_num, result_text, buffer);
                    return false;
                }
                catch (EX_E e)
                {
                    NetWorkError::handle_net_work_exception(line_num, result_text, buffer, "StartNetwork");
                    return false;
                }
            }

            NetWorkError::handle_net_work_call_error(line_num, result_text, buffer, "StartNetwork");
            return false;
        }

        inline bool handle_stop_net_work(const std::string &line,
                                         int line_num,
                                         std::string &result_text,
                                         Glib::RefPtr<Gtk::TextBuffer> buffer,
                                         bool is_imported)
        {
            if (!is_imported)
            {
                ImportError::is_net_imported(line_num, result_text, buffer, is_imported, "StopNetwork()");
                return false;
            }

            static const std::regex stop_net_work_re("StopNetwork\\(\\);");
            std::smatch match;

            if (std::regex_search(line, match, stop_net_work_re))
            {
                try
                {
                    return handle_stop_net_work_sub_func(line_num, result_text, buffer);
                }
                catch (EX_IA ia)
                {
                    NetWorkError::handle_net_work_invalid_argument(line_num, result_text, buffer);
                }
                catch (EX_E e)
                {
                    NetWorkError::handle_net_work_exception(line_num, result_text, buffer, "StopNetwork");
                    return false;
                }
            }

            NetWorkError::handle_net_work_call_error(line_num, result_text, buffer, "StopNetwork");
            return false;
        }

        inline bool handle_fetch_http(const std::string &line,
                                      int line_num,
                                      std::string &result_text,
                                      Glib::RefPtr<Gtk::TextBuffer> buffer,
                                      bool is_imported)
        {
            if (!is_imported)
            {
                ImportError::is_net_imported(line_num, result_text, buffer, is_imported, "FetchHTTP()");
                return false;
            }

            static const std::regex fetch_http_re("FetchHTTP\\(\\s*\"([^\"]+)\"\\s*\\)\\s*;");
            std::smatch match;

            if (std::regex_search(line, match, fetch_http_re))
            {
                try
                {
                    return handle_fetch_http_sub_func(match[1].str(), line_num, result_text, buffer);
                }
                catch (EX_IA ia)
                {
                    NetWorkError::handle_net_work_invalid_argument(line_num, result_text, buffer);
                    return false;
                }
                catch (EX_E e)
                {
                    NetWorkError::handle_net_work_exception(line_num, result_text, buffer, "FetchHTTP");
                    return false;
                }
            }

            NetWorkError::handle_net_work_call_error(line_num, result_text, buffer, "FetchHTTP");
            return false;
        }

        inline bool handle_get_request(const std::string &line,
                                       int line_num,
                                       std::string &result_text,
                                       Glib::RefPtr<Gtk::TextBuffer> buffer,
                                       bool is_imported,
                                       const std::map<std::string, std::string> &str_vars)
        {
            if (!is_imported)
            {
                ImportError::is_net_imported(line_num, result_text, buffer, is_imported, "GetRequest()");
                return false;
            }

            static const std::regex get_request_re(R"(\s*GetRequest\s*\(\s*([a-zA-Z_][a-zA-Z0-9_]*)\s*\)\s*;\s*)");
            std::smatch match;

            if (std::regex_match(line, match, get_request_re))
            {
                try
                {
                    const std::string variable_name = match[1].str();
                    const auto url = str_vars.find(variable_name);
                    if (url == str_vars.end())
                    {
                        result_text += ErrorLogic::build_msg(line_num, "'" + variable_name + "' is not a defined string variable.\n");
                        ErrorLogic::highlight_line(buffer, line_num);
                        return false;
                    }

                    return handle_get_request_sub_func(url->second, line_num, result_text, buffer);
                }
                catch (EX_IA ia)
                {
                    NetWorkError::handle_net_work_invalid_argument(line_num, result_text, buffer);
                    return false;
                }
                catch (EX_E e)
                {
                    NetWorkError::handle_net_work_exception(line_num, result_text, buffer, "GetRequest");
                    return false;
                }
            }

            NetWorkError::handle_net_work_call_error(line_num, result_text, buffer, "GetRequest");
            return false;
        }

        inline bool handle_get_network_interfaces(const std::string &line,
                                                  int line_num,
                                                  std::string &result_text,
                                                  Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                  bool is_imported)
        {
            if (!is_imported)
            {
                ImportError::is_net_imported(line_num, result_text, buffer, is_imported, "GetNetworkInterfaces()");
                return false;
            }

            static const std::regex get_network_interfaces_re(R"(\s*GetNetworkInterfaces\s*\(\s*\)\s*;\s*)");
            if (std::regex_match(line, get_network_interfaces_re))
            {
                return handle_get_network_interfaces_sub_func(line_num, result_text, buffer);
            }

            NetWorkError::handle_net_work_call_error(line_num, result_text, buffer, "GetNetworkInterfaces");
            return false;
        }

        inline bool handle_get_wifi_interfaces(const std::string &line,
                                               int line_num,
                                               std::string &result_text,
                                               Glib::RefPtr<Gtk::TextBuffer> buffer,
                                               bool is_imported)
        {
            if (!is_imported)
            {
                ImportError::is_net_imported(line_num, result_text, buffer, is_imported, "GetWiFiInterfaces()");
                return false;
            }

            static const std::regex get_wifi_interfaces_re(R"(\s*GetWiFiInterfaces\s*\(\s*\)\s*;\s*)");
            if (std::regex_match(line, get_wifi_interfaces_re))
            {
                return handle_get_wifi_interfaces_sub_func(line_num, result_text, buffer);
            }

            NetWorkError::handle_net_work_call_error(line_num, result_text, buffer, "GetWiFiInterfaces");
            return false;
        }

        inline bool handle_lookup_host(const std::string &line,
                                       int line_num,
                                       std::string &result_text,
                                       Glib::RefPtr<Gtk::TextBuffer> buffer,
                                       bool is_imported)
        {
            if (!is_imported)
            {
                ImportError::is_net_imported(line_num, result_text, buffer, is_imported, "LookupHost()");
                return false;
            }

            static const std::regex lookup_host_re("LookupHost\\(\\);");
            std::smatch match;

            if (std::regex_search(line, match, lookup_host_re))
            {
                try
                {
                    std::string hostName = match[1].str();
                    WRITABLE writable(hostName.begin(), hostName.end());
                    writable.push_back('\0');

                    return handle_lookup_host_sub_func(writable.data(), line_num, result_text, buffer);
                }
                catch (EX_IA ia)
                {
                    NetWorkError::handle_net_work_invalid_argument(line_num, result_text, buffer);
                    return false;
                }
                catch (EX_E e)
                {
                    NetWorkError::handle_net_work_exception(line_num, result_text, buffer, "LookupHost");
                    return false;
                }
            }

            NetWorkError::handle_net_work_call_error(line_num, result_text, buffer, "LookupHost");
            return false;
        }

        inline bool handle_lookup_addr(const std::string &line,
                                       int line_num,
                                       std::string &result_text,
                                       Glib::RefPtr<Gtk::TextBuffer> buffer,
                                       bool is_imported)
        {
            if (!is_imported)
            {
                ImportError::is_net_imported(line_num, result_text, buffer, is_imported, "LookupAddr()");
                return false;
            }

            static const std::regex lookup_addr_re("LookupAddr\\(\\s*([a-zA-Z][a-zA-Z0-9_]*)\\);");
            std::smatch match;

            if (std::regex_search(line, match, lookup_addr_re))
            {
                try
                {
                    std::string ipAddr = match[1].str();
                    WRITABLE writable(ipAddr.begin(), ipAddr.end());
                    writable.push_back('\0');

                    char *p_ipAddr = writable.data();

                    return handle_lookup_addr_sub_func(p_ipAddr, line_num, result_text, buffer);
                }
                catch (EX_IA ia)
                {
                    NetWorkError::handle_net_work_invalid_argument(line_num, result_text, buffer);
                    return false;
                }
                catch (EX_E e)
                {
                    NetWorkError::handle_net_work_exception(line_num, result_text, buffer, "LookupAddr");
                    return false;
                }
            }

            NetWorkError::handle_net_work_call_error(line_num, result_text, buffer, "LookupAddr");
            return false;
        }

        /* LookupCNAME */
        inline bool handle_lookup_cname(const std::string &line,
                                        int line_num,
                                        std::string &result_text,
                                        Glib::RefPtr<Gtk::TextBuffer> buffer,
                                        bool is_imported)
        {
            if (!is_imported)
            {
                ImportError::is_net_imported(line_num, result_text, buffer, is_imported, "LookupCNAME()");
                return false;
            }

            static const std::regex lookup_cname_re("LookupCNAME\\(\\s*([a-zA-Z][a-zA-Z0-9_]*)\\);");
            std::smatch match;

            if (std::regex_search(line, match, lookup_cname_re))
            {
                try
                {
                    std::string hostName = match[1].str();
                    WRITABLE writable(hostName.begin(), hostName.end());

                    writable.push_back('\0');
                    char *p_hostName = writable.data();

                    return handle_lookup_cname_sub_func(p_hostName, line_num, result_text, buffer);
                }
                catch (EX_IA ia)
                {
                    NetWorkError::handle_net_work_invalid_argument(line_num, result_text, buffer);
                    return false;
                }
                catch (EX_E e)
                {
                    NetWorkError::handle_net_work_exception(line_num, result_text, buffer, "LookupCNAME");
                    return false;
                }
            }

            NetWorkError::handle_net_work_call_error(line_num, result_text, buffer, "LookupCNAME");
            return false;
        }
    }

    namespace Assembly
    {
        inline bool handle_build_ipv4_header_ASM(const std::string &line,
                                                 int line_num,
                                                 std::string &result_text,
                                                 Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                 bool is_imported,
                                                 const std::map<std::string, std::string> &str_vars)
        {
            if (!is_imported)
            {
                ImportError::is_net_imported(line_num, result_text, buffer, is_imported, "BuildIPv4HeaderASM()");
                return false;
            }

            static const std::regex build_ipv4_header_asm_re("BuildIPv4HeaderASM\\(\\s*([^;]+)\\s*\\);");
            std::smatch match;

            if (std::regex_search(line, match, build_ipv4_header_asm_re))
            {
                try
                {
                    return BuildIPv4Header(PUCharToStringMatch(str_vars, 1, match));
                }
                catch (EX_IA ia)
                {
                    NetWorkError::handle_net_work_invalid_argument(line_num, result_text, buffer);
                    return false;
                }
                catch (EX_E e)
                {
                    NetWorkError::handle_net_work_exception(line_num, result_text, buffer, "BuildIPv4HeaderASM");
                    return false;
                }
            }

            NetWorkError::handle_net_work_call_error(line_num, result_text, buffer, "BuildIPv4HeaderASM");
            return false;
        }
    }

    inline bool handle_wlan_enumerator_interfaces(const std::string &line,
                                                  int line_num,
                                                  std::string &result_text,
                                                  Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                  bool is_imported)
    {
        if (!is_imported)
        {
            ImportError::is_net_imported(line_num, result_text, buffer, is_imported, "WlanEnumeratorInterfaces()");
            return false;
        }

        static const std::regex wlan_enumerator_interfaces_re("WlanEnumeratorInterfaces\\(\\);");
        std::smatch match;

        if (std::regex_search(line, match, wlan_enumerator_interfaces_re))
        {
            try
            {
                return handle_wlan_enumerator_interfaces_sub_func(line_num, result_text, buffer);
            }
            catch (EX_IA ia)
            {
                NetWorkError::handle_net_work_invalid_argument(line_num, result_text, buffer);
                return false;
            }
            catch (EX_E e)
            {
                NetWorkError::handle_net_work_exception(line_num, result_text, buffer, "WlanEnumeratorInterfaces");
                return false;
            }
        }

        NetWorkError::handle_net_work_call_error(line_num, result_text, buffer, "WlanEnumeratorInterfaces");
        return false;
    }

    /* WlanExtractPsdIEDataList */
    inline bool handle_wlan_extract_psd_ied_data_list(const std::string &line,
                                                      int line_num,
                                                      std::string &result_text,
                                                      Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                      bool is_imported)
    {
        if (!is_imported)
        {
            ImportError::is_net_imported(line_num, result_text, buffer, is_imported, "WlanExtractPsdIEDataList()");
            return false;
        }

        static const std::regex wlan_extract_psd_ied_data_list_re("WlanExtractPsdIEDataList\\(\\s*([a-zA-Z][a-zA-Z0-9_]*)\\);");
        std::smatch match;

        if (std::regex_search(line, match, wlan_extract_psd_ied_data_list_re))
        {
            try
            {
                std::unique_ptr<wchar_t[]> format(string_to_lpwstr(match[1].str()));
                if (!format)
                {
                    NetWorkError::handle_net_work_invalid_argument(line_num, result_text, buffer);
                    return false;
                }

                return handle_wlan_extract_psd_ie_data_list_sub_func(format.get(), line_num, result_text, buffer);
            }
            catch (EX_IA ia)
            {
                NetWorkError::handle_net_work_invalid_argument(line_num, result_text, buffer);
                return false;
            }
            catch (EX_E e)
            {
                NetWorkError::handle_net_work_exception(line_num, result_text, buffer, "WlanExtractPsdIEDataList");
                return false;
            }
        }

        NetWorkError::handle_net_work_call_error(line_num, result_text, buffer, "WlanExtractPsdIEDataList");
        return false;
    }

    /**
     * @brief WlanSetPsdIEDataList関数
     *
     * @param 第1引数 送信データ [1]
     * @param 第2引数 送信データ [2]
     * @param 第3引数 送信データ [3]
     * @param 第4引数 strFormat
     *
     */
    inline bool handle_wlan_set_psd_ie_data_list(const std::string &line,
                                                 int line_num,
                                                 std::string &result_text,
                                                 Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                 bool is_imported)
    {
        if (!is_imported)
        {
            ImportError::is_net_imported(line_num, result_text, buffer, is_imported, "WlanSetPsdIEDataList()");
            return false;
        }

        static const std::regex wlan_set_psd_ie_data_list_re("WlanSetPsdIEDataList\\(\\s*([0-9]+)\\s*\\,\\s*([0-9]+)\\s*\\,\\s*([0-9]+)\\s*\\,\\s*([a-zA-Z][a-zA-Z0-9_]*)\\);");
        std::smatch match;

        if (std::regex_search(line, match, wlan_set_psd_ie_data_list_re))
        {
            try
            {
                SENDDATA a1 = std::stoi(match[1]);
                SENDDATA a2 = std::stoi(match[2]);
                SENDDATA a3 = std::stoi(match[3]);
                std::unique_ptr<wchar_t[]> format(string_to_lpwstr(match[4].str()));
                if (!format)
                {
                    NetWorkError::handle_net_work_invalid_argument(line_num, result_text, buffer);
                    return false;
                }

                return handle_wlan_set_psd_ie_data_list_sub_func(a1, a2, a3, format.get(), line_num, result_text, buffer);
            }
            catch (EX_IA ia)
            {
                NetWorkError::handle_net_work_invalid_argument(line_num, result_text, buffer);
                return false;
            }
            catch (EX_E e)
            {
                NetWorkError::handle_net_work_exception(line_num, result_text, buffer, "WlanSetPsdIEDataList");
                return false;
            }
        }

        NetWorkError::handle_net_work_call_error(line_num, result_text, buffer, "WlanSetPsdIEDataList");
        return false;
    }

    /* WlanGetAvailableNetworkList */
    inline bool handle_wlan_get_available_net_work_list(const std::string &line,
                                                        int line_num,
                                                        std::string &result_text,
                                                        Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                        bool is_imported)
    {
        if (!is_imported)
        {
            ImportError::is_net_imported(line_num, result_text, buffer, is_imported, "WlanGetAvailableNetworkList()");
            return false;
        }

        static const std::regex wlan_get_available_net_work_list_re("WlanGetAvailableNetworkList\\(\\);");
        std::smatch match;

        if (std::regex_search(line, match, wlan_get_available_net_work_list_re))
        {
            try
            {
                return handle_wlan_get_available_net_work_list_sub_func(line_num, result_text, buffer);
            }
            catch (EX_IA ia)
            {
                NetWorkError::handle_net_work_invalid_argument(line_num, result_text, buffer);
                return false;
            }
            catch (EX_E e)
            {
                NetWorkError::handle_net_work_exception(line_num, result_text, buffer, "WlanGetAvailableNetworkList");
                return false;
            }
        }

        NetWorkError::handle_net_work_call_error(line_num, result_text, buffer, "WlanGetAvailableNetworkList");
        return false;
    }

    inline bool handle_wlan_get_profile(const std::string &line,
                                        int line_num,
                                        std::string &result_text,
                                        Glib::RefPtr<Gtk::TextBuffer> buffer,
                                        bool is_imported)
    {
        if (!is_imported)
        {
            ImportError::is_net_imported(line_num, result_text, buffer, is_imported, "WlanGetProfile()");
            return false;
        }

        static const std::regex wlan_get_profile_re("WlanGetProfile\\(\\);");
        std::smatch match;

        if (std::regex_search(line, match, wlan_get_profile_re))
        {
            try
            {
                return handle_wlan_get_profile_sub_func(line_num, result_text, buffer);
            }
            catch (EX_IA ia)
            {
                NetWorkError::handle_net_work_invalid_argument(line_num, result_text, buffer);
                return false;
            }
            catch (EX_E e)
            {
                NetWorkError::handle_net_work_exception(line_num, result_text, buffer, "WlanGetProfile");
                return false;
            }
        }

        NetWorkError::handle_net_work_call_error(line_num, result_text, buffer, "WlanGetProfile");
        return false;
    }

    /* WlanGetProfileCustomUserData */
    inline bool handle_wlan_get_profile_custom_user_data(const std::string &line,
                                                         int line_num,
                                                         std::string &result_text,
                                                         Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                         bool is_imported)
    {
        if (!is_imported)
        {
            ImportError::is_windows_imported(line_num, result_text, buffer, is_imported, "WlanGetProfileCustomUserData()");
            return false;
        }

        static const std::regex wlan_get_profile_custom_user_data_re("WlanGetProfileCustomUserData\\(\\);");
        std::smatch match;

        if (std::regex_search(line, match, wlan_get_profile_custom_user_data_re))
        {
            try
            {
                return handle_wlan_get_profile_custom_user_data_sub_func(line_num, result_text, buffer);
            }
            catch (EX_IA ia)
            {
                NetWorkError::handle_net_work_invalid_argument(line_num, result_text, buffer);
                return false;
            }
            catch (EX_E e)
            {
                NetWorkError::handle_net_work_exception(line_num, result_text, buffer, "WlanGetProfileCustomUserData");
                return false;
            }
        }

        NetWorkError::handle_net_work_call_error(line_num, result_text, buffer, "WlanGetProfileCustomUserData");
        return false;
    }

    inline bool handle_wlan_get_profile_list(const std::string &line,
                                             int line_num,
                                             std::string &result_text,
                                             Glib::RefPtr<Gtk::TextBuffer> buffer,
                                             bool is_imported)
    {
        if (!is_imported)
        {
            ImportError::is_net_imported(line_num, result_text, buffer, is_imported, "WlanGetProfileList()");
            return false;
        }

        static const std::regex wlan_get_profile_list_re("WlanGetProfileList\\(\\);");
        std::smatch match;

        if (std::regex_search(line, match, wlan_get_profile_list_re))
        {
            try
            {
                return handle_wlan_get_profile_list_sub_func(line_num, result_text, buffer);
            }
            catch (EX_IA ia)
            {
                NetWorkError::handle_net_work_invalid_argument(line_num, result_text, buffer);
                return false;
            }
            catch (EX_E e)
            {
                NetWorkError::handle_net_work_exception(line_num, result_text, buffer, "WlanGetProfileList");
                return false;
            }
        }

        NetWorkError::handle_net_work_call_error(line_num, result_text, buffer, "WlanGetProfileList");
        return false;
    }

    /* WlanGetSecuritySettings */
    inline bool handle_wlan_get_security_settings(const std::string &line,
                                                  int line_num,
                                                  std::string &result_text,
                                                  Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                  bool is_imported)
    {
        if (!is_imported)
        {
            ImportError::is_net_imported(line_num, result_text, buffer, is_imported, "WlanGetSecuritySettings()");
            return false;
        }

        static const std::regex wlan_get_security_settings_re("WlanGetSecuritySettings\\(\\s*([0-9]+)\\s*\\);");
        std::smatch match;

        if (std::regex_search(line, match, wlan_get_security_settings_re))
        {
            try
            {
                const unsigned long value = std::stoul(match[1]);
                if (value > MAXDWORD || !WlanSecurableObjectEnum(static_cast<DWORD>(value)))
                {
                    NetWorkError::handle_net_work_invalid_argument(line_num, result_text, buffer);
                    return false;
                }

                const WLAN_SECURABLE_OBJECT secObject = static_cast<WLAN_SECURABLE_OBJECT>(value);
                return handle_wlan_get_security_settings_sub_func(secObject, line_num, result_text, buffer);
            }
            catch (EX_IA ia)
            {
                NetWorkError::handle_net_work_invalid_argument(line_num, result_text, buffer);
                return false;
            }
            catch (EX_E e)
            {
                NetWorkError::handle_net_work_exception(line_num, result_text, buffer, "WlanGetSecuritySettings");
                return false;
            }
        }

        NetWorkError::handle_net_work_call_error(line_num, result_text, buffer, "WlanGetSecuritySettings");
        return false;
    }

    /* WlanGetSupportedDeviceServices */
    inline bool handle_wlan_get_supported_device_services(const std::string &line,
                                                          int line_num,
                                                          std::string &result_text,
                                                          Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                          bool is_imported)
    {
        if (!is_imported)
        {
            ImportError::is_net_imported(line_num, result_text, buffer, is_imported, "WlanGetSupportedDeviceServices()");
            return false;
        }

        static const std::regex wlan_get_supported_device_services_re("WlanGetSupportedDeviceServices\\(\\);");
        std::smatch match;

        if (std::regex_search(line, match, wlan_get_supported_device_services_re))
        {
            try
            {
                return handle_wlan_get_supported_device_services_sub_func(line_num, result_text, buffer);
            }
            catch (EX_IA ia)
            {
                NetWorkError::handle_net_work_invalid_argument(line_num, result_text, buffer);
                return false;
            }
            catch (EX_E e)
            {
                NetWorkError::handle_net_work_exception(line_num, result_text, buffer, "WlanGetSupportedDeviceServices");
                return false;
            }
        }

        NetWorkError::handle_net_work_call_error(line_num, result_text, buffer, "WlanGetSupportedDeviceServices");
        return false;
    }

    /* WlanQueryAutoConfigParameter */
    inline bool handle_wlan_query_auto_config_parameter(const std::string &line,
                                                        int line_num,
                                                        std::string &result_text,
                                                        Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                        bool is_imported)
    {
        if (!is_imported)
        {
            ImportError::is_net_imported(line_num, result_text, buffer, is_imported, "WlanQueryAutoConfigParameter()");
            return false;
        }

        static const std::regex wlan_query_auto_config_parameter_re("WlanQueryAutoConfigParameter\\(\\s*([0-9]+)\\s*\\,\\s*([0-9]+)\\s*\\);");
        std::smatch match;

        if (std::regex_search(line, match, wlan_query_auto_config_parameter_re))
        {
            try
            {
                DWORD wlanAutoConfCode = std::stoul(match[1]);
                DWORD wlanOpCodeValueType = std::stoul(match[2]);

                return handle_wlan_query_auto_config_parameter_sub_func(wlanAutoConfCode, wlanOpCodeValueType, line_num, result_text, buffer);
            }
            catch (EX_IA ia)
            {
                NetWorkError::handle_net_work_invalid_argument(line_num, result_text, buffer);
                return false;
            }
            catch (EX_E e)
            {
                NetWorkError::handle_net_work_exception(line_num, result_text, buffer, "WlanQueryAutoConfigParameter");
                return false;
            }
        }

        NetWorkError::handle_net_work_call_error(line_num, result_text, buffer, "WlanQueryAutoConfigParameter");
        return false;
    }

    /* WlanReasonCodeToString */
    inline bool handle_wlan_reason_code_to_string(const std::string &line,
                                                  int line_num,
                                                  std::string &result_text,
                                                  Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                  bool is_imported)
    {
        if (!is_imported)
        {
            ImportError::is_net_imported(line_num, result_text, buffer, is_imported, "WlanReasonCodeToString()");
            return false;
        }

        static const std::regex wlan_reason_code_to_string_re("WlanReasonCodeToString\\(\\);");
        std::smatch match;

        if (std::regex_search(line, match, wlan_reason_code_to_string_re))
        {
            try
            {
                return handle_wlan_reason_code_to_string_sub_func(line_num, result_text, buffer);
            }
            catch (EX_IA ia)
            {
                NetWorkError::handle_net_work_invalid_argument(line_num, result_text, buffer);
                return false;
            }
            catch (EX_E e)
            {
                NetWorkError::handle_net_work_exception(line_num, result_text, buffer, "WlanReasonCodeToString");
                return false;
            }
        }

        NetWorkError::handle_net_work_call_error(line_num, result_text, buffer, "WlanReasonCodeToString");
        return false;
    }
}

#endif // NETWORCONTROLSK_HPP