// Copyright 2026 The UD Browser Authors
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.
#ifndef CHROME_BROWSER_UD_DOMAINS_UD_DOMAIN_NAVIGATION_THROTTLE_H_
#define CHROME_BROWSER_UD_DOMAINS_UD_DOMAIN_NAVIGATION_THROTTLE_H_
#include "content/public/browser/navigation_throttle.h"
namespace content { class NavigationThrottleRegistry; }
namespace ud_domains {
class UdDomainNavigationThrottle final : public content::NavigationThrottle {
 public:
  explicit UdDomainNavigationThrottle(content::NavigationThrottleRegistry& registry);
  ~UdDomainNavigationThrottle() override;
  UdDomainNavigationThrottle(const UdDomainNavigationThrottle&) = delete;
  UdDomainNavigationThrottle& operator=(const UdDomainNavigationThrottle&) = delete;
  static void MaybeCreateAndAdd(content::NavigationThrottleRegistry& registry);
  ThrottleCheckResult WillStartRequest() override;
  ThrottleCheckResult WillRedirectRequest() override;
  const char* GetNameForLogging() override;
 private:
  ThrottleCheckResult MaybeRoute();
};
}  // namespace ud_domains
#endif  // CHROME_BROWSER_UD_DOMAINS_UD_DOMAIN_NAVIGATION_THROTTLE_H_
