# DealAudita-web 🕵️‍♂️

Herramienta de auditoría web ética que analiza **únicamente información pública** disponible para cualquier visitante.

## ✨ Funciones
- Verifica estado y velocidad del servidor
- Detecta protección activa (ej: Cloudflare)
- Revisa encabezados de seguridad
- Muestra información del certificado SSL
- Escanea puertos comunes abiertos
- Intenta detectar CMS y tecnologías
- Genera informes numerados automáticamente

## ⚠️ Aviso Legal
Solo para fines educativos y auditoría de sitios **propios o con autorización expresa**. No realiza intrusiones ni ataques.

## 🛠️ Uso en Termux
```bash
pkg install clang curl openssl nmap -y
clang++ DealAudita-web.cpp -o DealAudita-web -std=c++17
chmod +x DealAudita-web
./DealAudita-web

