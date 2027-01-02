# NHL 20 online connection files

Public client files for playing NHL 20 (CUSA15447, the shipped game 1.00 or update 1.20) on a CrossCrease server. The
runtime package ships them in its `online\` folder, and `tools\crosscrease-nhl20.exe play` (or
`tools\run_nhl20_online.ps1`) reads them.

- `server_connection.json`: the default server (`nhl20.crosscrease.com`) and its ports, NHL 20's
  own block so it can share a machine with an NHL 17 server: sign-in 32318 and the PSN WebAPI 32319
  (TLS against the CrossCrease CA), CTS 32314, redirector 42231. The game's redirector URL has port
  42230 built in; the start program's HTTP host override sends it to `redirector_tcp_port`. The
  game's own Blaze connection uses the redirector's answer.
- `generated/nhl20-crosscrease-ca.xml`: the in-memory trust patch. It replaces the game's GOS 2015
  CA modulus with the CrossCrease CA's public modulus, so the game checks the server's certificate
  as usual. It has one block per game version (1.00 and 1.20); the runtime applies the one of the
  running game.
- `generated/crosscrease-ca-cert.pem` and `generated/trust-manifest.json`: the public CA
  certificate and the patch's checksums. This is the same CrossCrease CA as NHL 17's servers.

No private keys, credentials, account data or game files are in this folder. The packaging script
refuses to package it if a private key appears here.
