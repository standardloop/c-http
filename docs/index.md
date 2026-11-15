# API Reference

## Enumerations

---

### HTTPCode

```cpp
enum HTTPCode
```

| Value                               | Description |
| ----------------------------------- | ----------- |
| `HTTPContinue`                      |             |
| `HTTPSwitchingProtocols`            |             |
| `HTTPProcessing`                    |             |
| `HTTPEarlyHints`                    |             |
| `HTTPOK`                            |             |
| `HTTPCreated`                       |             |
| `HTTPAccepted`                      |             |
| `HTTPNonAuthoritativeInformation`   |             |
| `HTTPNoContent`                     |             |
| `HTTPResetContent`                  |             |
| `HTTPPartialContent`                |             |
| `HTTPMultiStatus`                   |             |
| `HTTPAlreadyReported`               |             |
| `HTTPIMUsed`                        |             |
| `HTTPMultipleChoices`               |             |
| `HTTPMovedPermanently`              |             |
| `HTTPFound`                         |             |
| `HTTPSeeOther`                      |             |
| `HTTPNotModified`                   |             |
| `HTTPUseProxy`                      |             |
| `HTTPunused`                        |             |
| `HTTPTemporaryRedirect`             |             |
| `HTTPPermanentRedirect`             |             |
| `HTTPBadRequest`                    |             |
| `HTTPUnauthorized`                  |             |
| `HTTPPaymentRequired`               |             |
| `HTTPForbidden`                     |             |
| `HTTPNotFound`                      |             |
| `HTTPMethodNotAllowed`              |             |
| `HTTPNotAcceptable`                 |             |
| `HTTPProxyAuthenticationRequired`   |             |
| `HTTPRequestTimeout`                |             |
| `HTTPConflict`                      |             |
| `HTTPGone`                          |             |
| `HTTPLengthRequired`                |             |
| `HTTPPreconditionFailed`            |             |
| `HTTPContentTooLarge`               |             |
| `HTTPPayloadTooLarge`               |             |
| `HTTPURITooLong`                    |             |
| `HTTPUnsupportedMediaType`          |             |
| `HTTPRangeNotSatisfiable`           |             |
| `HTTPExpectationFailed`             |             |
| `HTTPImATeapot`                     |             |
| `HTTPMisdirectedRequest`            |             |
| `HTTPUnprocessableContent`          |             |
| `HTTPUnprocessableEntity`           |             |
| `HTTPLocked`                        |             |
| `HTTPFailedDependency`              |             |
| `HTTPTooEarly`                      |             |
| `HTTPUpgradeRequired`               |             |
| `HTTPPreconditionRequired`          |             |
| `HTTPTooManyRequests`               |             |
| `HTTPRequestHeaderFieldsTooLarge`   |             |
| `HTTPUnavailableForLegalReasons`    |             |
| `HTTPInternalServerError`           |             |
| `HTTPNotImplemented`                |             |
| `HTTPBadGateway`                    |             |
| `HTTPServiceUnavailable`            |             |
| `HTTPGatewayTimeout`                |             |
| `HTTPHTTPVersionNotSupported`       |             |
| `HTTPVariantAlsoNegotiates`         |             |
| `HTTPInsufficientStorage`           |             |
| `HTTPLoopDetected`                  |             |
| `HTTPNotExtended`                   |             |
| `HTTPNetworkAuthenticationRequired` |             |

## Functions

---

### HTTPClass

```cpp
char * HTTPClass(enum HTTPCode)
```

---

### HTTPStatusCodeToString

```cpp
char * HTTPStatusCodeToString(enum HTTPCode, bool)
```
