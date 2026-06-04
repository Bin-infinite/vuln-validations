# Sanitizer Validation Run Summary

- Repository: /home/kery-qi/yf/gnutls
- Commit: e21700cebd9f02c89b760fbc4001761c686b490a
- Binary: /home/kery-qi/yf/gnutls/build/src
- Binary SHA-256: None
- Case: case-002
- File: lib/x509/pkcs7.c
- Function: gnutls_pkcs7_get_signature_info
- Type: Double Free
- Runs: 5
- Sanitizer detected: UBSan, ASan
