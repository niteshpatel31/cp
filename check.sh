ls ~/Learning/cp                       # Makefile  cpfetch.sh
chmod +x ~/Learning/cp/cpfetch
for t in curl perl jq g++ make; do command -v $t >/dev/null && echo "ok  $t" || echo "MISSING $t"; done
