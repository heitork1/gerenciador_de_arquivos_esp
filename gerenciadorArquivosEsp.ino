#include <FS.h>
#include <LittleFS.h>

void listarArquivos()
{
  Serial.println("\n--- Listando Arquivos no LittleFS ---");
  File root = LittleFS.open("/");
  File file = root.openNextFile();

  if (!file)
  {
    Serial.println("Nenhum arquivo encontrado ou erro ao abrir diretorio.");
    return;
  }

  while (file)
  {
    Serial.print("ARQUIVO: ");
    Serial.print(file.name());
    Serial.print("\tTAMANHO: ");
    Serial.println(file.size() / 1024.0, 3); // Tamanho em KB com 3 casas decimais
    file = root.openNextFile();
  }
  Serial.println("-------------------------------------\n");
}

void apagarArquivo(String path)
{
  Serial.print("Tentando apagar: ");
  Serial.println(path);

  if (LittleFS.exists(path))
  {
    if (LittleFS.remove(path))
    {
      Serial.println("- Arquivo apagado com SUCESSO");
    }
    else
    {
      Serial.println("- FALHA ao apagar arquivo");
    }
  }
  else
  {
    Serial.println("- Arquivo NAO existe (verifique se colocou a barra '/' antes do nome)");
  }
}

void setup()
{
  Serial.begin(115200);

  if (!LittleFS.begin(true))
  {
    Serial.println("Erro ao montar LittleFS");
    return;
  }

  Serial.print("Espaço Total LittleFS: ");
  Serial.print(LittleFS.totalBytes() / 1024);
  Serial.println(" KB");

  Serial.print("Espaço Usado: ");
  Serial.print(LittleFS.usedBytes() / 1024);
  Serial.println(" KB");

  Serial.println("Digite 'D /nome.ext' para deletar (ex: D /index.html)");
  Serial.println("Digite 'L' para listar novamente.");
}

void loop()
{

  if (Serial.available())
  {
    String comando = Serial.readStringUntil('\n');
    comando.trim(); // Remove espaços extras e quebra de linha

    if (comando.equalsIgnoreCase("L"))
    {
      listarArquivos();
    }
    else if (comando.startsWith("D "))
    {
      // Pega o nome do arquivo após o "D " (índice 2 em diante)
      String nomeArquivo = comando.substring(2);
      apagarArquivo(nomeArquivo);
      listarArquivos(); // Lista novamente para confirmar
    }
    else
    {
      Serial.println("Comando desconhecido. Use 'L' ou 'D /arquivo.txt'");
    }
  }
}
