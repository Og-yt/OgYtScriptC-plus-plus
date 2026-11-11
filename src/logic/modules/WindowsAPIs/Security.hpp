#ifndef SECURITY_HPP
#define SECURITY_HPP

#include <windows.h>
#include <regex>
#include <string>
#include <vector>
#include "StringToLPWSTR.hpp"
#include "../../ErrorLogic.hpp"
#include "../../ErrorMessages/Messages.hpp"
#include "SecurityController/SecurityControllerConfig.hpp"
#include "SecurityController/RustSecurity.h"

#include "StringToLPWSTR.hpp"
#include "StringToWString.hpp"

namespace SecurityControl
{
    namespace Rust
    {
        inline bool handle_get_file_acl_rust(const std::string &line,
                                             int line_num,
                                             std::string &result_text,
                                             Glib::RefPtr<Gtk::TextBuffer> buffer,
                                             bool is_imported)
        {
            if (!is_imported)
            {
                ImportError::is_windows_imported(line_num, result_text, buffer, is_imported, "GetFileAcl()");
                return false;
            }

            static const std::regex get_file_acl_re(R"acl(GetFileAclRust\s*\(\s*"([^"]+)"\s*\)\s*;)acl");
            std::smatch match;
            if (!std::regex_match(line, match, get_file_acl_re))
            {
                SecurityError::handle_security_controller_error_call_error(line_num, result_text, buffer, "GetFileAcl");
                return false;
            }

            try
            {
                const std::wstring path = string_to_wstring(match[1].str());
                if (path.empty())
                {
                    SecurityError::handle_security_controller_error_invalid_argument(line_num, result_text, buffer);
                    return false;
                }

                return RustSecurity::PrintFileAclRust(path, line_num, result_text, buffer);
            }
            catch (const std::invalid_argument &)
            {
                SecurityError::handle_security_controller_error_invalid_argument(line_num, result_text, buffer);
                return false;
            }
            catch (const std::exception &)
            {
                SecurityError::handle_security_controller_error_exception(line_num, result_text, buffer, "GetFileAcl");
                return false;
            }
        }

        inline bool handle_generate_token_rust(const std::string &line,
                                               int line_num,
                                               std::string &result_text,
                                               Glib::RefPtr<Gtk::TextBuffer> buffer,
                                               bool is_imported)
        {
            if (!is_imported)
            {
                ImportError::is_net_imported(line_num, result_text, buffer, is_imported, "GenerateTokenRust()");
                return false;
            }

            static const std::regex generate_token_rust_re("GenerateTokenRust\\(\\s*([a-zA-Z][a-zA-Z0-9_])\\);");
            std::smatch match;

            if (std::regex_search(line, match, generate_token_rust_re))
            {
                try
                {
                    return RustSecurity::GenerateTokenRust(line_num, result_text, buffer);
                }
                catch (EX_IA ia)
                {
                    SecurityError::handle_security_controller_error_invalid_argument(line_num, result_text, buffer);
                    return false;
                }
                catch (EX_E e)
                {
                    SecurityError::handle_security_controller_error_exception(line_num, result_text, buffer, "GenerateTokenRust");
                    return false;
                }
            }

            SecurityError::handle_security_controller_error_call_error(line_num, result_text, buffer, "GenerateTokenRust");
            return false;
        }

        inline bool handle_file_access_right_control(const std::string &line,
                                                     int line_num,
                                                     std::string &result_text,
                                                     Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                     bool is_imported)
        {
            if (!is_imported)
            {
                ImportError::is_windows_imported(line_num, result_text, buffer, is_imported, "FileAccessRightControl()");
                return false;
            }

            static const std::regex file_access_right_control_re("FileAccessRightControl\\(\\s*([a-zA-Z][a-zA-Z0-9_]*)\\,\\s*([a-zA-Z][a-zA-Z0-9_]*)\\,\\s*([a-zA-Z][a-zA-Z0-9_]*)\\);");
            std::smatch match;

            if (std::regex_search(line, match, file_access_right_control_re))
            {
                try
                {
                    const std::wstring path = string_to_wstring(match[1].str());
                    const std::wstring sid = string_to_wstring(match[2].str());
                    std::string access_mask = match[3].str();
                    
                    if (access_mask == "FILE_GENERIC_READ")
                    {
                        return RustSecurity::FileAccessRightControl(path, sid, std::stoi(access_mask), line_num, result_text, buffer);
                    }
                    else 
                    {
                        return false;
                    }
                }
                catch (EX_IA ia)
                {
                    SecurityError::handle_security_controller_error_invalid_argument(line_num, result_text, buffer);
                    return false;
                }
                catch (EX_E e)
                {
                    SecurityError::handle_security_controller_error_exception(line_num, result_text, buffer, "FileAccessRightControl");
                    return false;
                }
            }

            SecurityError::handle_security_controller_error_call_error(line_num, result_text, buffer, "FileAccessRightControl");
            return false;
        }
    }

    namespace Get
    {
        /**
         *
         * @brief セキュリティ記述子を取得する関数
         *
         * @param 第1引数 targetPath
         * @param 第2引数 objectType
         */
        inline bool handle_get_security_descriptor(const std::string &line,
                                                   int line_num,
                                                   std::string &result_text,
                                                   Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                   bool is_imported)
        {
            if (!is_imported)
            {
                ImportError::is_windows_imported(line_num, result_text, buffer, is_imported, "GetSecurityDescriptor()");
                return false;
            }

            static const std::regex get_security_descriptor_re("GetSecurityDescriptor\\(\\s*([a-zA-Z][a-zA-Z0-9_]*)\\,\\s*([a-zA-Z][a-zA-Z0-9_]*)\\,\\s*([a-zA-Z][a-zA-Z0-9_]*)\\);");
            std::smatch match;

            if (std::regex_search(line, match, get_security_descriptor_re))
            {
                try
                {
                    LPCWSTR target_path = string_to_lpwstr(match[1].str());

                    handle_get_security_descriptor_sub_func(match, target_path, line_num, result_text, buffer);
                    delete[] target_path;
                    return false;
                }
                catch (const std::invalid_argument &ia)
                {
                    SecurityError::handle_security_controller_error_invalid_argument(line_num, result_text, buffer);
                    return false;
                }
                catch (const std::exception &e)
                {
                    SecurityError::handle_security_controller_error_exception(line_num, result_text, buffer, "GetSecurityDescriptor");
                    return false;
                }
            }

            SecurityError::handle_security_controller_error_call_error(line_num, result_text, buffer, "GetSecurityDescriptor");
            return false;
        }

        /**
         *
         * @brief
         *
         */
        inline bool handle_get_security_descriptor_owner(const std::string &line,
                                                         int line_num,
                                                         std::string &result_text,
                                                         Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                         bool is_imported)
        {
            if (!is_imported)
            {
                ImportError::is_windows_imported(line_num, result_text, buffer, is_imported, "GetSecurityDescriptorOwner()");
                return false;
            }

            static const std::regex get_security_descriptor_owner_re("GetSecurityDescriptorOwner\\(\\s*([a-zA-Z][a-zA-Z0-9_]*)\\)");
            std::smatch match;

            if (std::regex_search(line, match, get_security_descriptor_owner_re))
            {
                try
                {
                    LPCWSTR target_path = string_to_lpwstr(match[1].str());

                    handle_get_security_descriptor_owner_sub_func(match, target_path, line_num, result_text, buffer);
                    std::wstring msg = L"Retrieving owner details for: ";
                    msg += target_path;
                    msg += L"\n";

                    int size = WideCharToMultiByte(CP_UTF8,
                                                   0,
                                                   msg.c_str(),
                                                   -1,
                                                   nullptr,
                                                   0,
                                                   nullptr,
                                                   nullptr);
                    std::string utf8(size - 1, '\0');
                    WideCharToMultiByte(CP_UTF8,
                                        0,
                                        msg.c_str(),
                                        -1,
                                        utf8.data(),
                                        size,
                                        nullptr,
                                        nullptr);

                    result_text += utf8;

                    delete[] target_path;
                    return true;
                }
                catch (const std::invalid_argument &ia)
                {
                    SecurityError::handle_security_controller_error_invalid_argument(line_num, result_text, buffer);
                    return false;
                }
                catch (const std::exception &e)
                {
                    SecurityError::handle_security_controller_error_exception(line_num, result_text, buffer, "GetSecurityDescriptorOwner");
                    return false;
                }
            }

            SecurityError::handle_security_controller_error_call_error(line_num, result_text, buffer, "GetSecurityDescriptorOwner");
            return false;
        }

        /**
         *
         * @biref セキュリティ記述子コントロールとリビジョン情報を取得する関数
         *
         */
        inline bool handle_get_security_descriptor_control(const std::string &line,
                                                           int line_num,
                                                           std::string &result_text,
                                                           Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                           bool is_imported)
        {
            if (!is_imported)
            {
                ImportError::is_windows_imported(line_num, result_text, buffer, is_imported, "GetSecurityDescriptorControl()");
                return false;
            }

            static const std::regex get_security_descriptor_control_re("GetSecurityDescriptorControl\\(\\);");
            std::smatch match;

            if (std::regex_search(line, match, get_security_descriptor_control_re))
            {
                try
                {
                    return handle_get_security_descriptor_control_sub_func(line_num, result_text, buffer);
                }
                catch (const std::invalid_argument &ia)
                {
                    SecurityError::handle_security_controller_error_invalid_argument(line_num, result_text, buffer);
                    return false;
                }
                catch (const std::exception &e)
                {
                    SecurityError::handle_security_controller_error_exception(line_num, result_text, buffer, "GetSecurityDescriptorControl");
                    return false;
                }
            }

            SecurityError::handle_security_controller_error_call_error(line_num, result_text, buffer, "GetSecurityDescriptorControl");
            return false;
        }

        /**
         *
         * @brief 指定されたセキュリティ記述子の随意アクセス制御リスト(DACL)へのポインターを取得する関数。
         *
         */
        inline bool handle_get_security_descriptor_dacl(const std::string &line,
                                                        int line_num,
                                                        std::string &result_text,
                                                        Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                        bool is_imported)
        {
            if (!is_imported)
            {
                ImportError::is_windows_imported(line_num, result_text, buffer, is_imported, "GetSecurityDescriptorDacl()");
                return false;
            }

            static const std::regex get_security_descriptor_dacl_re("GetSecurityDescriptorDacl\\(\\);");
            std::smatch match;

            if (std::regex_search(line, match, get_security_descriptor_dacl_re))
            {
                try
                {
                    return handle_get_security_descriptor_dacl_sub_func(line_num, result_text, buffer);
                }
                catch (const std::invalid_argument &ia)
                {
                    SecurityError::handle_security_controller_error_invalid_argument(line_num, result_text, buffer);
                    return false;
                }
                catch (const std::exception &e)
                {
                    SecurityError::handle_security_controller_error_exception(line_num, result_text, buffer, "GetSecurityDescriptorDacl");
                    return false;
                }
            }

            SecurityError::handle_security_controller_error_call_error(line_num, result_text, buffer, "GetSecurityDescriptorDacl");
            return false;
        }

        inline bool handle_get_security_descriptor_group(const std::string &line,
                                                         int line_num,
                                                         std::string &result_text,
                                                         Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                         bool is_imported)
        {
            if (!is_imported)
            {
                ImportError::is_windows_imported(line_num, result_text, buffer, is_imported, "GetSecurityDescriptorGroup()");
                return false;
            }

            static const std::regex get_security_descriptor_group_re("GetSecurityDescriptorGroup\\(\\);");
            std::smatch match;

            if (std::regex_search(line, match, get_security_descriptor_group_re))
            {
                try
                {
                    return handle_get_security_descriptor_group_sub_func(line_num, result_text, buffer);
                }
                catch (const std::invalid_argument &ia)
                {
                    SecurityError::handle_security_controller_error_invalid_argument(line_num, result_text, buffer);
                    return false;
                }
                catch (const std::exception &e)
                {
                    SecurityError::handle_security_controller_error_exception(line_num, result_text, buffer, "GetSecurityDescriptorGroup");
                    return false;
                }
            }

            SecurityError::handle_security_controller_error_call_error(line_num, result_text, buffer, "GetSecurityDescriptorGroup");
            return false;
        }

        /**
         *
         * @brief 構造的に有効なセキュリティ記述子をバイト単位で返す関数
         *
         */
        inline bool handle_get_security_descriptor_length(const std::string &line,
                                                          int line_num,
                                                          std::string &result_text,
                                                          Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                          bool is_imported)
        {
            if (!is_imported)
            {
                ImportError::is_windows_imported(line_num, result_text, buffer, is_imported, "GetSecurityDescriptorLength()");
                return false;
            }

            static const std::regex get_security_descriptor_length_re("GetSecurityDescriptorLength\\(\\);");
            std::smatch match;

            if (std::regex_search(line, match, get_security_descriptor_length_re))
            {
                try
                {
                    return handle_get_security_descriptor_length_sub_func(line_num, result_text, buffer);
                }
                catch (const std::invalid_argument &ia)
                {
                    SecurityError::handle_security_controller_error_invalid_argument(line_num, result_text, buffer);
                    return false;
                }
                catch (const std::exception &e)
                {
                    SecurityError::handle_security_controller_error_exception(line_num, result_text, buffer, "GetSecurityDescriptorLength");
                    return false;
                }
            }

            SecurityError::handle_security_controller_error_call_error(line_num, result_text, buffer, "GetSecurityDescriptorLength");
            return false;
        }

        inline bool handle_get_security_descriptor_rm_control(const std::string &line,
                                                              int line_num,
                                                              std::string &result_text,
                                                              Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                              bool is_imported)
        {
            if (!is_imported)
            {
                ImportError::is_windows_imported(line_num, result_text, buffer, is_imported, "GetSecurityDescriptorRMControl()");
                return false;
            }

            static const std::regex get_security_descriptor_rm_control_re("GetSecurityDescriptorRMControl\\(\\);");
            std::smatch match;

            if (std::regex_search(line, match, get_security_descriptor_rm_control_re))
            {
                try
                {
                    return handle_get_security_descriptor_rm_control_sub_func(line_num, result_text, buffer);
                }
                catch (const std::invalid_argument &ia)
                {
                    SecurityError::handle_security_controller_error_invalid_argument(line_num, result_text, buffer);
                    return false;
                }
                catch (const std::exception &e)
                {
                    SecurityError::handle_security_controller_error_exception(line_num, result_text, buffer, "GetSecurityDescriptorRMControl");
                    return false;
                }
            }

            SecurityError::handle_security_controller_error_call_error(line_num, result_text, buffer, "GetSecurityDescriptorRMControl");
            return false;
        }
    }

    namespace Set
    {
        inline bool handle_audit_set_global_sacl_a(const std::string &line,
                                                   int line_num,
                                                   std::string &result_text,
                                                   Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                   bool is_imported)
        {
            if (!is_imported)
            {
                ImportError::is_windows_imported(line_num, result_text, buffer, is_imported, "AuditSetGlobalSaclA()");
                return false;
            }

            static const std::regex audit_set_global_sacl_a_re("AuditSetGlobalSaclA\\(\\);");
            std::smatch match;

            if (std::regex_search(line, match, audit_set_global_sacl_a_re))
            {
                try
                {
                    return handle_audit_set_global_sacl_a_sub_func(line_num, result_text, buffer);
                }
                catch (const std::invalid_argument &ia)
                {
                    SecurityError::handle_security_controller_error_invalid_argument(line_num, result_text, buffer);
                    return false;
                }
                catch (const std::exception &e)
                {
                    SecurityError::handle_security_controller_error_exception(line_num, result_text, buffer, "AuditSetGlobalSaclA");
                    return false;
                }
            }

            SecurityError::handle_security_controller_error_call_error(line_num, result_text, buffer, "AuditSetGlobalSacl");
            return false;
        }

        inline bool handle_audit_set_per_user_policy(const std::string &line,
                                                     int line_num,
                                                     std::string &result_text,
                                                     Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                     bool is_imported)
        {
            if (!is_imported)
            {
                ImportError::is_windows_imported(line_num, result_text, buffer, is_imported, "AuditSetPerUserPolicy()");
                return false;
            }

            static const std::regex audit_set_per_user_policy_re("AuditSetPerUserPolicy\\(\\);");
            std::smatch match;

            if (std::regex_search(line, match, audit_set_per_user_policy_re))
            {
                try
                {
                    return handle_audit_set_per_user_policy_sub_func(line_num, result_text, buffer);
                }
                catch (const std::invalid_argument &ia)
                {
                    SecurityError::handle_security_controller_error_invalid_argument(line_num, result_text, buffer);
                    return false;
                }
                catch (const std::exception &e)
                {
                    SecurityError::handle_security_controller_error_exception(line_num, result_text, buffer, "AuditSetPerUserPolicy");
                    return false;
                }
            }

            SecurityError::handle_security_controller_error_call_error(line_num, result_text, buffer, "AuditSetPerUserPolicy");
            return false;
        }

        inline bool handle_audit_set_security(const std::string &line,
                                              int line_num,
                                              std::string &result_text,
                                              Glib::RefPtr<Gtk::TextBuffer> buffer,
                                              bool is_imported)
        {
            if (!is_imported)
            {
                ImportError::is_windows_imported(line_num, result_text, buffer, is_imported, "AuditSetSecurity()");
                return false;
            }

            static const std::regex audit_set_security_re("AuditSetSecurity\\(\\);");
            std::smatch match;

            if (std::regex_search(line, match, audit_set_security_re))
            {
                try
                {
                    return handle_audit_set_security_sub_func(line_num, result_text, buffer);
                }
                catch (const std::invalid_argument &ia)
                {
                    SecurityError::handle_security_controller_error_invalid_argument(line_num, result_text, buffer);
                    return false;
                }
                catch (const std::exception &e)
                {
                    SecurityError::handle_security_controller_error_exception(line_num, result_text, buffer, "AuditSetSecurity");
                    return false;
                }
            }

            SecurityError::handle_security_controller_error_call_error(line_num, result_text, buffer, "AuditSetSecurity");
            return false;
        }

        inline bool handle_audit_set_system_policy(const std::string &line,
                                                   int line_num,
                                                   std::string &result_text,
                                                   Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                   bool is_imported)
        {
            if (!is_imported)
            {
                ImportError::is_windows_imported(line_num, result_text, buffer, is_imported, "AuditSetSystemPolicy()");
                return false;
            }

            static const std::regex audit_set_system_policy_re("AuditSetSystemPolicy\\(\\s*([0-9]+)\\s*\\);");
            std::smatch match;

            if (std::regex_search(line, match, audit_set_system_policy_re))
            {
                try
                {
                    DWORD type = std::stoul(match[1]);

                    return handle_audit_set_system_policy_sub_func(type, line_num, result_text, buffer);
                }
                catch (const std::invalid_argument &ia)
                {
                    SecurityError::handle_security_controller_error_invalid_argument(line_num, result_text, buffer);
                    return false;
                }
                catch (const std::exception &e)
                {
                    SecurityError::handle_security_controller_error_exception(line_num, result_text, buffer, "AuditSetSystemPolicy");
                    return false;
                }
            }

            SecurityError::handle_security_controller_error_call_error(line_num, result_text, buffer, "AuditSetSystemPolicy");
            return false;
        }
    }
    namespace Audit
    {
        /**
         *
         * @brief 使用可能な監視ポリシーを列挙する関数
         *
         */
        inline bool handle_audit_enumerate_categories(const std::string &line,
                                                      int line_num,
                                                      std::string &result_text,
                                                      Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                      bool is_imported)
        {
            if (!is_imported)
            {
                ImportError::is_windows_imported(line_num, result_text, buffer, is_imported, "AuditEnumerateCategories()");
                return false;
            }

            static const std::regex audit_enumerate_categories_re("AuditEnumerateCategories\\(\\);");
            std::smatch match;

            if (std::regex_search(line, match, audit_enumerate_categories_re))
            {
                try
                {
                    return handle_audit_enumerate_categories_sub_func(line_num, result_text, buffer);
                }
                catch (const std::invalid_argument &ia)
                {
                    SecurityError::handle_security_controller_error_invalid_argument(line_num, result_text, buffer);
                    return false;
                }
                catch (const std::exception &e)
                {
                    SecurityError::handle_security_controller_error_exception(line_num, result_text, buffer, "AuditEnumerateCategories");
                    return false;
                }
            }

            SecurityError::handle_security_controller_error_call_error(line_num, result_text, buffer, "AuditEnumerateCategories");
            return false;
        }

        /**
         *
         * @brief ユーザーごとの監査ポリシーが指定されているユーザーを列挙する関数
         *
         */
        inline bool handle_audit_enumerate_per_user_policy(const std::string &line,
                                                           int line_num,
                                                           std::string &result_text,
                                                           Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                           bool is_imported)
        {
            if (!is_imported)
            {
                ImportError::is_windows_imported(line_num, result_text, buffer, is_imported, "AuditEnueratePerUserPolicy()");
                return false;
            }

            static const std::regex audit_enumerate_per_user_policy_re("AuditEnumeratePerUserPolicy\\(\\);");
            std::smatch match;

            if (std::regex_search(line, match, audit_enumerate_per_user_policy_re))
            {
                try
                {
                    return handle_audit_enumerate_per_user_policy_sub_func(line_num, result_text, buffer);
                }
                catch (const std::invalid_argument &ia)
                {
                    SecurityError::handle_security_controller_error_invalid_argument(line_num, result_text, buffer);
                    return false;
                }
                catch (const std::exception &e)
                {
                    SecurityError::handle_security_controller_error_exception(line_num, result_text, buffer, "AuditEnumeratePerUserPolicy");
                    return false;
                }
            }

            SecurityError::handle_security_controller_error_call_error(line_num, result_text, buffer, "AuditEnumeratePerUserPolicy");
            return false;
        }

        /**
         *
         * @brief 使用可能な監査ポリシーサブカテゴリを列挙する関数
         *
         */
        inline bool handle_audit_lookup_category_guid_from_categoryid(const std::string &line,
                                                                      int line_num,
                                                                      std::string &result_text,
                                                                      Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                                      bool is_imported)
        {
            if (!is_imported)
            {
                ImportError::is_windows_imported(line_num, result_text, buffer, is_imported, "AuditLookupCategoryGuidFromCategoryId()");
                return false;
            }

            static const std::regex audit_lookup_category_guid_from_categoryid_re("AuditLookupCategoryGuidFromCategoryId\\(\\);");
            std::smatch match;

            if (std::regex_search(line, match, audit_lookup_category_guid_from_categoryid_re))
            {
                try
                {
                    return handle_audit_lookup_category_guid_from_category_id_sub_func(line_num, result_text, buffer);
                }
                catch (const std::invalid_argument &ia)
                {
                    SecurityError::handle_security_controller_error_invalid_argument(line_num, result_text, buffer);
                    return false;
                }
                catch (const std::exception &e)
                {
                    SecurityError::handle_security_controller_error_exception(line_num, result_text, buffer, "AuditLookupCategoryGuidFromCategoryId");
                    return false;
                }
            }

            SecurityError::handle_security_controller_error_call_error(line_num, result_text, buffer, "AuditLookupCategoryGuidFromCategoryId");
            return false;
        }

        /**
         *
         * @brief
         *
         */
        inline bool handle_audit_lookup_category_id_from_category_guid(const std::string &line,
                                                                       int line_num,
                                                                       std::string &result_text,
                                                                       Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                                       bool is_imported)
        {
            if (!is_imported)
            {
                ImportError::is_windows_imported(line_num, result_text, buffer, is_imported, "AuditLookupCategoryIdFromCategoryGUID()");
                return false;
            }

            static const std::regex audit_lookup_category_id_from_category_guid_re("AuditLookupCategoryIdFromCategoryGUID\\(\\);");
            std::smatch match;

            if (std::regex_search(line, match, audit_lookup_category_id_from_category_guid_re))
            {
                try
                {
                    return handle_audit_lookup_category_id_from_category_guid_sub_func(line_num, result_text, buffer);
                }
                catch (const std::invalid_argument &ia)
                {
                    SecurityError::handle_security_controller_error_invalid_argument(line_num, result_text, buffer);
                    return false;
                }
                catch (const std::exception &e)
                {
                    SecurityError::handle_security_controller_error_exception(line_num, result_text, buffer, "AuditLookupCategoryIdFromCategoryGUID");
                    return false;
                }
            }

            SecurityError::handle_security_controller_error_call_error(line_num, result_text, buffer, "AuditLookupCategoryIdFromCategoryGUID");
            return false;
        }

        inline bool handle_audit_lookup_category_name_a(const std::string &line,
                                                        int line_num,
                                                        std::string &result_text,
                                                        Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                        bool is_imported)
        {
            if (!is_imported)
            {
                ImportError::is_windows_imported(line_num, result_text, buffer, is_imported, "AuditLookupCategoryNameA()");
                return false;
            }

            static const std::regex audit_lookup_category_name_a_re("AuditLookupCategoryNameA\\(\\);");
            std::smatch match;

            if (std::regex_search(line, match, audit_lookup_category_name_a_re))
            {
                try
                {
                    return handle_audit_lookup_category_name_a_sub_func(line_num, result_text, buffer);
                }
                catch (const std::invalid_argument &ia)
                {
                    SecurityError::handle_security_controller_error_invalid_argument(line_num, result_text, buffer);
                    return false;
                }
                catch (const std::exception &e)
                {
                    SecurityError::handle_security_controller_error_exception(line_num, result_text, buffer, "AuditLookupCategoryNameA");
                    return false;
                }
            }

            SecurityError::handle_security_controller_error_call_error(line_num, result_text, buffer, "AuditLookupCategoryNameA");
            return false;
        }

        inline bool handle_audit_query_global_scal_a(const std::string &line,
                                                     int line_num,
                                                     std::string &result_text,
                                                     Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                     bool is_imported)
        {
            if (!is_imported)
            {
                ImportError::is_windows_imported(line_num, result_text, buffer, is_imported, "AuditQueryGlobalScalA()");
                return false;
            }

            static const std::regex audit_query_global_scal_a_re("AuditQueryGlobalScalA\\s*\\(\\s*\\)\\s*;");
            std::smatch match;

            if (std::regex_search(line, match, audit_query_global_scal_a_re))
            {
                return handle_audit_query_global_scal_a_sub_func(line_num, result_text, buffer);
            }

            SecurityError::handle_security_controller_error_call_error(line_num, result_text, buffer, "AuditQueryGlobalScalA");
            return false;
        }

        inline bool handle_audit_query_per_user_policy(const std::string &line,
                                                       int line_num,
                                                       std::string &result_text,
                                                       Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                       bool is_imported)
        {
            if (!is_imported)
            {
                ImportError::is_windows_imported(line_num, result_text, buffer, is_imported, "AuditQueryPerUserPolicy()");
                return false;
            }

            static const std::regex audit_query_per_user_policy_re("AuditQueryPerUserPolicy\\(\\);");
            std::smatch match;

            if (std::regex_search(line, match, audit_query_per_user_policy_re))
            {
                try
                {
                    return handle_audit_query_per_user_policy_sub_func(line_num, result_text, buffer);
                }
                catch (const std::invalid_argument &ia)
                {
                    SecurityError::handle_security_controller_error_invalid_argument(line_num, result_text, buffer);
                    return false;
                }
                catch (const std::exception &e)
                {
                    SecurityError::handle_security_controller_error_exception(line_num, result_text, buffer, "AuditQueryPerUserPolicy");
                    return false;
                }
            }

            SecurityError::handle_security_controller_error_call_error(line_num, result_text, buffer, "AuditQueryPerUserPolicy");
            return false;
        }

        inline bool handle_audit_query_security(const std::string &line,
                                                int line_num,
                                                std::string &result_text,
                                                Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                bool is_imported)
        {
            if (!is_imported)
            {
                ImportError::is_windows_imported(line_num, result_text, buffer, is_imported, "AuditQuerySecurity()");
                return false;
            }

            static const std::regex audit_query_security_re("AuditQuerySecurity\\(\\);");
            std::smatch match;

            if (std::regex_search(line, match, audit_query_security_re))
            {
                try
                {
                    return handle_audit_query_security_sub_func(line_num, result_text, buffer);
                }
                catch (const std::invalid_argument &ia)
                {
                    SecurityError::handle_security_controller_error_invalid_argument(line_num, result_text, buffer);
                    return false;
                }
                catch (const std::exception &e)
                {
                    SecurityError::handle_security_controller_error_exception(line_num, result_text, buffer, "AuditQuerySecurity");
                    return false;
                }
            }

            SecurityError::handle_security_controller_error_call_error(line_num, result_text, buffer, "AuditQuerySecurity");
            return false;
        }

        inline bool handle_audit_query_system_policy(const std::string &line,
                                                     int line_num,
                                                     std::string &result_text,
                                                     Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                     bool is_imported)
        {
            if (!is_imported)
            {
                ImportError::is_windows_imported(line_num, result_text, buffer, is_imported, "AuditQuerySystemPolicy()");
                return false;
            }

            static const std::regex audit_query_system_policy_re("AuditQuerySystemPolicy\\(\\);");
            std::smatch match;

            if (std::regex_search(line, match, audit_query_system_policy_re))
            {
                try
                {
                    return handle_audit_query_system_policy_sub_func(line_num, result_text, buffer);
                }
                catch (const std::invalid_argument &ia)
                {
                    SecurityError::handle_security_controller_error_invalid_argument(line_num, result_text, buffer);
                    return false;
                }
                catch (const std::exception &e)
                {
                    SecurityError::handle_security_controller_error_exception(line_num, result_text, buffer, "AuditQuerySystemPolicy");
                    return false;
                }
            }

            SecurityError::handle_security_controller_error_call_error(line_num, result_text, buffer, "AuditQuerySystemPolicy");
            return false;
        }
    }

    namespace LSA
    {
        inline bool handle_lsa_add_account_rights(const std::string &line,
                                                  int line_num,
                                                  std::string &result_text,
                                                  Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                  bool is_imported)
        {
            if (!is_imported)
            {
                ImportError::is_windows_imported(line_num, result_text, buffer, is_imported, "LsaAddAccountRights()");
                return false;
            }

            static const std::regex lsa_add_account_rights_re("LsaAddAccountRights\\(\\s*([0-9]+)\\s*\\);");
            std::smatch match;

            if (std::regex_search(line, match, lsa_add_account_rights_re))
            {
                try
                {
                    ULONG rightsCount = std::stoul(match[1]);

                    return handle_lsa_add_account_rights_sub_func(rightsCount, line_num, result_text, buffer);
                }
                catch (const std::invalid_argument &ia)
                {
                    SecurityError::handle_security_controller_error_invalid_argument(line_num, result_text, buffer);
                    return false;
                }
                catch (const std::exception &e)
                {
                    SecurityError::handle_security_controller_error_exception(line_num, result_text, buffer, "LsaAddAccountRights");
                    return false;
                }
            }

            SecurityError::handle_security_controller_error_call_error(line_num, result_text, buffer, "LsaAddAccountRights");
            return false;
        }

        inline bool handle_lsa_call_authentication_package(const std::string &line,
                                                           int line_num,
                                                           std::string &result_text,
                                                           Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                           bool is_imported)
        {
            if (!is_imported)
            {
                ImportError::is_windows_imported(line_num, result_text, buffer, is_imported, "LsaCallAuthenticationPackage()");
                return false;
            }

            static const std::regex lsa_call_authentication_package_re("LsaCallAuthenticationPackage\\(\\s*([a-zA-Z][a-zA-Z0-9_]*)\\);");
            std::smatch match;

            if (std::regex_search(line, match, lsa_call_authentication_package_re))
            {
                try
                {
                    std::string process = match[1];
                    const char *processName = process.c_str();

                    return handle_lsa_call_authentication_package_sub_func(processName, line_num, result_text, buffer);
                }
                catch (const std::invalid_argument &ia)
                {
                    SecurityError::handle_security_controller_error_invalid_argument(line_num, result_text, buffer);
                    return false;
                }
                catch (const std::exception &e)
                {
                    SecurityError::handle_security_controller_error_exception(line_num, result_text, buffer, "LsaCallAuthenticationPackage");
                    return false;
                }
            }

            SecurityError::handle_security_controller_error_call_error(line_num, result_text, buffer, "LsaCallAuthenticationPackage");
            return false;
        }

        inline bool handle_lsa_create_trunsted_domain_ex(const std::string &line,
                                                         int line_num,
                                                         std::string &result_text,
                                                         Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                         bool is_imported)
        {
            if (!is_imported)
            {
                ImportError::is_windows_imported(line_num, result_text, buffer, is_imported, "LsaCreateTrustedDomainEx");
                return false;
            }

            static const std::regex lsa_create_trunsted_domain_ex_re("LsaCreateTrunstedDomainEx\\(\\);");
            std::smatch match;

            if (std::regex_search(line, match, lsa_create_trunsted_domain_ex_re))
            {
                try
                {
                    return handle_lsa_create_trusted_domain_ex_sub_func(line_num, result_text, buffer);
                }
                catch (const std::invalid_argument &ia)
                {
                    SecurityError::handle_security_controller_error_invalid_argument(line_num, result_text, buffer);
                    return false;
                }
                catch (const std::exception &e)
                {
                    SecurityError::handle_security_controller_error_exception(line_num, result_text, buffer, "LsaCreateTrustedDomainEx");
                }
            }

            SecurityError::handle_security_controller_error_call_error(line_num, result_text, buffer, "LsaCreateTrastedDomainEx");
            return false;
        }

        inline bool handle_lsa_enumerate_account_rights(const std::string &line,
                                                        int line_num,
                                                        std::string &result_text,
                                                        Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                        bool is_imported)
        {
            if (!is_imported)
            {
                ImportError::is_windows_imported(line_num, result_text, buffer, is_imported, "LsaEnumerateAccountRights");
                return false;
            }

            static const std::regex lsa_enumerate_account_rights_re("LsaEnumerateAccountRights\\(\\);");
            std::smatch match;

            if (std::regex_search(line, match, lsa_enumerate_account_rights_re))
            {
                try
                {
                    return handle_lsa_enumerate_account_rights_sub_func(L"Administrator", line_num, result_text, buffer);
                }
                catch (const std::invalid_argument &ia)
                {
                    SecurityError::handle_security_controller_error_invalid_argument(line_num, result_text, buffer);
                    return false;
                }
                catch (const std::exception &e)
                {
                    SecurityError::handle_security_controller_error_exception(line_num, result_text, buffer, "LsaEnumerateAccountRights");
                    return false;
                }
            }

            SecurityError::handle_security_controller_error_call_error(line_num, result_text, buffer, "LsaEnumerateAccountRights");
            return false;
        }

        /* LsaEnumerateAccountsWithUserRight */
        inline bool handle_lsa_enumerate_accounts_with_user_right(const std::string &line,
                                                                  int line_num,
                                                                  std::string &result_text,
                                                                  Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                                  bool is_imported)
        {
            if (!is_imported)
            {
                ImportError::is_windows_imported(line_num, result_text, buffer, is_imported, "LsaEnumerateAccountsWithUserRight");
                return false;
            }

            static const std::regex lsa_enumerate_accounts_with_user_right_re("LsaEnumerateAccountsWithUserRight\\(\\);");
            std::smatch match;

            if (std::regex_search(line, match, lsa_enumerate_accounts_with_user_right_re))
            {
                try
                {
                    return handle_lsa_enumerate_accounts_with_user_right_sub_func(line_num, result_text, buffer);
                }
                catch (const std::invalid_argument &ia)
                {
                    SecurityError::handle_security_controller_error_invalid_argument(line_num, result_text, buffer);
                    return false;
                }
                catch (const std::exception &e)
                {
                    SecurityError::handle_security_controller_error_exception(line_num, result_text, buffer, "LsaEnumerateAccountsWithUserRight");
                    return false;
                }
            }

            SecurityError::handle_security_controller_error_call_error(line_num, result_text, buffer, "LsaEnumerateAccountsWithUserRight");
            return false;
        }

        /* LsaEnumerateLogonSessions */
        inline bool handle_lsa_enumerate_logon_sessions(const std::string &line,
                                                        int line_num,
                                                        std::string &result_text,
                                                        Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                        bool is_imported)
        {
            if (!is_imported)
            {
                ImportError::is_windows_imported(line_num, result_text, buffer, is_imported, "LsaEnumerateLogonSessions");
                return false;
            }

            static const std::regex lsa_enumerate_logon_sessions_re("LsaEnumerateLogonSessions\\(\\);");
            std::smatch match;

            if (std::regex_search(line, match, lsa_enumerate_logon_sessions_re))
            {
                try
                {
                    return handle_lsa_enumerate_logon_sessions_sub_func(line_num, result_text, buffer);
                }
                catch (const std::invalid_argument &ia)
                {
                    SecurityError::handle_security_controller_error_invalid_argument(line_num, result_text, buffer);
                    return false;
                }
                catch (const std::exception &e)
                {
                    SecurityError::handle_security_controller_error_exception(line_num, result_text, buffer, "LsaEnumerateLogonSessions");
                    return false;
                }
            }

            SecurityError::handle_security_controller_error_call_error(line_num, result_text, buffer, "LsaEnumerateLogonSessions");
            return false;
        }

        /* LsaOpenTrustedDomainByName */
        inline bool handle_lsa_open_trusted_domain_by_name(const std::string &line,
                                                           int line_num,
                                                           std::string &result_text,
                                                           Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                           bool is_imported)
        {
            if (!is_imported)
            {
                ImportError::is_windows_imported(line_num, result_text, buffer, is_imported, "LsaOpenTrustedDomainByName");
                return false;
            }

            static const std::regex lsa_open_trusted_domain_by_name_re("LsaOpenTrustedDomainByName\\(\\);");
            std::smatch match;

            if (std::regex_search(line, match, lsa_open_trusted_domain_by_name_re))
            {
                try
                {
                    return handle_lsa_open_trusted_domain_by_name_sub_func(line_num, result_text, buffer);
                }
                catch (const std::invalid_argument &ia)
                {
                    SecurityError::handle_security_controller_error_invalid_argument(line_num, result_text, buffer);
                    return false;
                }
                catch (const std::exception &e)
                {
                    SecurityError::handle_security_controller_error_exception(line_num, result_text, buffer, "LsaOpenTrustedDomainByName");
                    return false;
                }
            }

            SecurityError::handle_security_controller_error_call_error(line_num, result_text, buffer, "LsaOpenTrustedDomainByName");
            return false;
        }

        /* LsaQueryDomainInformationPolicy */
        inline bool handle_query_domain_information_policy(const std::string &line,
                                                           int line_num,
                                                           std::string &result_text,
                                                           Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                           bool is_imported)
        {
            if (!is_imported)
            {
                ImportError::is_windows_imported(line_num, result_text, buffer, is_imported, "LsaQueryDomainInformationPolicy");
                return false;
            }

            static const std::regex query_domain_information_policy_re("LsaQueryDomainInformationPolicy\\(\\);");
            std::smatch match;

            if (std::regex_search(line, match, query_domain_information_policy_re))
            {
                try
                {
                    return handle_lsa_query_domain_information_policy_sub_func(line_num, result_text, buffer);
                }
                catch (const std::invalid_argument &ia)
                {
                    SecurityError::handle_security_controller_error_invalid_argument(line_num, result_text, buffer);
                    return false;
                }
                catch (const std::exception &e)
                {
                    SecurityError::handle_security_controller_error_exception(line_num, result_text, buffer, "LsaQueryDomainInformationPolicy");
                    return false;
                }
            }

            SecurityError::handle_security_controller_error_call_error(line_num, result_text, buffer, "LsaQueryDomainInformationPolicy");
            return false;
        }

        /* LsaQueryInformationPolicy */
        inline bool handle_lsa_query_information_policy(const std::string &line,
                                                        int line_num,
                                                        std::string &result_text,
                                                        Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                        bool is_imported)
        {
            if (!is_imported)
            {
                ImportError::is_windows_imported(line_num, result_text, buffer, is_imported, "LsaQueryInformationPolicy");
                return false;
            }

            static const std::regex lsa_query_information_policy_re("LsaQueryInformationPolicy\\(\\s*([0-9]+)\\s*\\);");
            std::smatch match;

            if (std::regex_search(line, match, lsa_query_information_policy_re))
            {
                try
                {
                    DWORD policyinformationclass = std::stoul(match[1]);

                    return handle_lsa_query_information_policy_sub_func(policyinformationclass, line_num, result_text, buffer);
                }
                catch (const std::invalid_argument &ia)
                {
                    SecurityError::handle_security_controller_error_invalid_argument(line_num, result_text, buffer);
                    return false;
                }
                catch (const std::exception &e)
                {
                    SecurityError::handle_security_controller_error_exception(line_num, result_text, buffer, "LsaQueryInformationPolicy");
                    return false;
                }
            }

            SecurityError::handle_security_controller_error_call_error(line_num, result_text, buffer, "LsaQueryInformationPolicy");
            return false;
        }
    }
}

#endif // SECURITY_HPP