#!/bin/sh
# Checks every line of certificates.txt with verify_lower.py
grep -v '^#' certificates.txt | while IFS='|' read row seq set; do
  python3 verify_lower.py $row "$seq" "$set" || exit 1
done
