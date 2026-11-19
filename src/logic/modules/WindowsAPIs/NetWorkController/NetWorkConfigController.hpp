#ifndef NETWORKCONFIG_HPP
#define NETWORKCONFIG_HPP

/* Test functions */
#include "TestConfig.hpp"

/* Cookie function */
#include "Cookie/CookieNew.h"

/* HTTPTrace */
#include "httptrace/GetHTTPConnectionTrace.h"
#include "httptrace/WithClientTrace.h"

/* HTTPUtility */
#include "HTTPUtility/DumpRequest.h"
#include "HTTPUtility/DumpRequestOut.h"
#include "HTTPUtility/DumpResponse.h"
#include "HTTPUtility/ReverseProxy.h"
#include "HTTPUtility/NewChunkedReader.h"
#include "HTTPUtility/NewChunkedWriter.h"

/* fCGI */
#include "fCGI/ProcessEnv.h"


#include "WlanEnumeratorInterfaces.hpp"
#include "WlanExtractPsdIEDataList.hpp"
#include "WlanSetPsdIEDataList.hpp"
#include "WlanGetAvailableNetworkList.hpp"
#include "WlanGetProfile.hpp"
#include "WlanGetProfileCustomUserData.hpp"
#include "WlanGetProfileList.hpp"
#include "WlanSecurableObjectEnum.hpp"
#include "WlanGetSecuritySettings.hpp"
#include "WlanGetSupportedDeviceServices.hpp"
#include "WlanQueryAutoConfigParameter.hpp"
#include "WlanReasonCodeToString.hpp"

/* Go Lang */
#include "GoStartNetwork.h"
#include "GoStopNetwork.h"
#include "GoNetworkInterfaces.h"
#include "FetchHTTP.h"
#include "GetRequest.h"

#include "LookupAddr.h"
#include "LookupCNAME.h"
#include "LookupHost.h"

#include "CreateServerGo.h"
#include "ServerPathRegisterGo.h"
#include "CreateServerAndMsgGo.h"

#include "ServeFileFS.h"
#include "ServeTLS.h"
#include "GoDNS.h"

#include "CanonicalHeaderKey.h"
#include "DetectContentType.h"
#include "DetectContentTypeSelect.h"

#include "Hijacker.h"
#include "ServerShutdown.h"

/* WiFiController */
#include "WiFiControllerConfig.hpp"

/* Assembly */
#include "Assembly/AssemblyNetWork.h"

#endif // NETWORKCONFIG_HPP