// Copyright 2026 The UD Browser Authors
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.
#include "chrome/browser/ud_domains/ud_domain_navigation_throttle.h"
#include <memory>
#include <string>
#include "content/public/browser/navigation_controller.h"
#include "content/public/browser/navigation_handle.h"
#include "content/public/browser/navigation_throttle_registry.h"
#include "content/public/browser/web_contents.h"
#include "net/base/escape.h"
#include "url/gurl.h"
namespace ud_domains {
namespace {
constexpr char kProxyEndpoint[] = "https://ars-proxy.arafsiddiqueador.workers.dev/";
bool IsUdDomainHost(const std::string& host) {
  for (const std::string suffix : {".ars", ".uidim", ".uidm", ".ud"}) {
    if (host.size() <= suffix.size() ||
        host.compare(host.size() - suffix.size(), suffix.size(), suffix) != 0)
      continue;
    const std::string label = host.substr(0, host.size() - suffix.size());
    return !label.empty() && label.find('.') == std::string::npos;
  }
  return false;
}
GURL MakeProxyUrl(const GURL& original) {
  std::string path = original.path().empty() ? "/" : original.path();
  if (original.has_query())
    path += "?" + original.query();
  const std::string target =
      std::string(kProxyEndpoint) + "?domain=" +
      net::EscapeQueryParamValue(original.host(), true) + "&path=" +
      net::EscapeQueryParamValue(path, true);
  GURL::Replacements replacements;
  if (original.has_ref())
    replacements.SetRefStr(original.ref());
  return GURL(target).ReplaceComponents(replacements);
}
}  // namespace
UdDomainNavigationThrottle::UdDomainNavigationThrottle(
    content::NavigationThrottleRegistry& registry)
    : content::NavigationThrottle(registry) {}
UdDomainNavigationThrottle::~UdDomainNavigationThrottle() = default;
void UdDomainNavigationThrottle::MaybeCreateAndAdd(
    content::NavigationThrottleRegistry& registry) {
  const auto& handle = registry.GetNavigationHandle();
  if (handle.IsInMainFrame() && !handle.IsSameDocument())
    registry.AddThrottle(std::make_unique<UdDomainNavigationThrottle>(registry));
}
content::NavigationThrottle::ThrottleCheckResult
UdDomainNavigationThrottle::WillStartRequest() { return MaybeRoute(); }
content::NavigationThrottle::ThrottleCheckResult
UdDomainNavigationThrottle::WillRedirectRequest() { return MaybeRoute(); }
content::NavigationThrottle::ThrottleCheckResult
UdDomainNavigationThrottle::MaybeRoute() {
  content::NavigationHandle& handle = *navigation_handle();
  const GURL original_url = handle.GetURL();
  if (!original_url.SchemeIsHTTPOrHTTPS() || !IsUdDomainHost(original_url.host()))
    return PROCEED;
  content::WebContents* contents = handle.GetWebContents();
  if (!contents)
    return PROCEED;
  content::NavigationController::LoadURLParams params(MakeProxyUrl(original_url));
  params.transition_type = handle.GetPageTransition();
  content::NavigationController& controller = contents->GetController();
  controller.LoadURLWithParams(std::move(params));
  if (content::NavigationEntry* entry = controller.GetVisibleEntry())
    entry->SetVirtualURL(original_url);
  return CANCEL_AND_IGNORE;
}
const char* UdDomainNavigationThrottle::GetNameForLogging() {
  return "UdDomainNavigationThrottle";
}
}  // namespace ud_domains
