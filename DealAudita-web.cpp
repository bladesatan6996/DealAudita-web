#include <iostream>
#include <fstream>
#include <string>
#include <sys/stat.h>
#include <ctime>
#include <cstdlib>

using namespace std;

class AuditoriaWeb {
private:
    string carpeta_reportes;
    int numero_reporte;

    bool crear_carpeta(const string& ruta) {
        struct stat info;
        if (stat(ruta.c_str(), &info) != 0)
            return mkdir(ruta.c_str(), 0700) == 0;
        return S_ISDIR(info.st_mode);
    }

    string obtener_fecha() {
        time_t ahora = time(nullptr);
        char buffer[80];
        strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", localtime(&ahora));
        return string(buffer);
    }

    void ejecutar(const string& comando, ofstream& reporte) {
        FILE* salida = popen((comando + " 2>/dev/null").c_str(), "r");
        if (!salida) {
            reporte << "  ❌ No se pudo obtener información\n";
            return;
        }
        char linea[1024];
        while (fgets(linea, sizeof(linea), salida)) {
            reporte << "  " << linea;
        }
        pclose(salida);
    }

public:
    AuditoriaWeb() : carpeta_reportes("./reportes_web"), numero_reporte(1) {
        crear_carpeta(carpeta_reportes);
        ifstream estado(carpeta_reportes + "/.estado");
        if (estado.is_open()) {
            estado >> numero_reporte;
            estado.close();
        }
    }

    void analizar(const string& url) {
        string nombre_reporte = carpeta_reportes + "/reporte_" + to_string(numero_reporte) + ".txt";
        ofstream reporte(nombre_reporte);

        if (!reporte.is_open()) {
            cout << "❌ No se pudo crear el archivo de resultados" << endl;
            return;
        }

        reporte << "==================================================\n";
        reporte << "📋 AUDITORÍA WEB ÉTICA - INFORMACIÓN PÚBLICA\n";
        reporte << "Fecha: " << obtener_fecha() << "\n";
        reporte << "Enlace analizado: " << url << "\n";
        reporte << "⚠️  Solo análisis de datos públicos, sin intrusión\n";
        reporte << "==================================================\n\n";

        string dominio = url;
        size_t pos = dominio.find("://");
        if (pos != string::npos) dominio = dominio.substr(pos + 3);
        pos = dominio.find("/");
        if (pos != string::npos) dominio = dominio.substr(0, pos);

        reporte << "🔎 Dominio: " << dominio << "\n\n";

        // 1. Respuesta del servidor
        reporte << "📡 1. Respuesta del servidor:\n";
        ejecutar("curl -I -s -o /dev/null -w 'Código: %{http_code}\\nTiempo: %{time_total} s\\n' " + url, reporte);
        reporte << "--------------------------------------------------\n\n";

        // 2. Encabezados y protección
        reporte << "🛡️  2. Protección y encabezados:\n";
        ejecutar("curl -s -I " + url + " | grep -iE 'Server|X-Content-Type-Options|X-Frame-Options|Strict-Transport-Security|Content-Security-Policy|X-Powered-By'", reporte);
        reporte << "--------------------------------------------------\n\n";

        // 3. Certificado SSL
        reporte << "🔒 3. Certificado de seguridad:\n";
        ejecutar("echo | openssl s_client -connect " + dominio + ":443 -showcerts 2>/dev/null | openssl x509 -noout -issuer -subject -dates", reporte);
        reporte << "--------------------------------------------------\n\n";

        // 4. Puertos abiertos
        reporte << "🔌 4. Puertos comunes abiertos:\n";
        ejecutar("nmap -Pn -p 80,443,8080,8443 -T4 --open " + dominio + " | grep open", reporte);
        reporte << "--------------------------------------------------\n\n";

        // 5. Detección de CMS y tecnologías
        reporte << "⚙️  5. Tecnologías y CMS detectados:\n";
        reporte << "  (Buscando huellas públicas)\n\n";
        
        // WordPress
        ejecutar("curl -s -L " + url + " | grep -i -E 'wp-content|wp-includes|WordPress' | head -1", reporte);
        // Joomla
        ejecutar("curl -s -L " + url + " | grep -i -E 'joomla|Joomla!' | head -1", reporte);
        // Drupal
        ejecutar("curl -s -L " + url + " | grep -i 'Drupal' | head -1", reporte);
        // Laravel / PHP
        ejecutar("curl -s -I " + url + " | grep -i 'laravel|PHP'", reporte);
        // Otras huellas
        ejecutar("curl -s -L " + url + " | grep -i -E 'react|vue|angular|next.js|nginx|apache' | head -3", reporte);
        
        reporte << "--------------------------------------------------\n\n";

        reporte << "✅ Análisis finalizado\n";

        reporte.close();

        ofstream estado(carpeta_reportes + "/.estado");
        estado << numero_reporte + 1;
        estado.close();

        cout << "✅ Reporte guardado en: " << nombre_reporte << endl;
        numero_reporte++;
    }
};

int main() {
    cout << "🌐 AUDITORÍA WEB ÉTICA\n";
    cout << "⚠️  Solo para análisis de información pública legal\n\n";

    AuditoriaWeb auditor;
    string enlace;

    cout << "Ingresa el enlace a analizar: ";
    getline(cin, enlace);

    if (enlace.empty()) {
        cout << "❌ No ingresaste ningún enlace" << endl;
        return 1;
    }

    auditor.analizar(enlace);
    return 0;
}

