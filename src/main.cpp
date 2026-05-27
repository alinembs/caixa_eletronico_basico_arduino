/**
Projeto de Caixa Eletrônico Básico usando Arduino

   Copyright (C) 2024, Aline Mariana.
   Released under the MIT License.
-----------------------------------------

keys": [ "1", "2", "3", "❎", 
        "4", "5", "6", "⏺️", 
        "7", "8", "9", "✅", 
        "⬅️", "0", ".", "➡️" ]
Botões Numéricos - 1,2,3,4,5,6,7,8,9,0
❎ - Botão de Cancelar
⬅️ - Botão de Sair
. - Botao de Decimal
⏺️ - Botão Desativado - Não Funciona.
✅ - Botão de OK
➡️  - Botão de Entrar 
-------------------------------------------------
**/

#include <LiquidCrystal.h>
#include <Keypad.h>
#include <LinkedList.h>

// LED Pins
#define LED_SUCCESS 10
#define LED_WARNING 11
#define LED_ERROR 12

// Conta struct
struct Conta {
  String usuario;
  String senha;
  float dinheiro;
};

LinkedList<Conta> contas = LinkedList<Conta>();
Conta conta_atual;

// LCD setup
LiquidCrystal lcd(4, 3, 2, 5, 6, 7);

// Keypad setup
const byte KEYPAD_ROWS = 4;
const byte KEYPAD_COLS = 4;
byte rowPins[KEYPAD_ROWS] = {9, 8, 1, 0};
byte colPins[KEYPAD_COLS] = {A3, A2, A1, A0};
char keys[KEYPAD_ROWS][KEYPAD_COLS] = {
  {'1', '2', '3', 'E'},
  {'4', '5', '6', 'C'},
  {'7', '8', '9', 'S'},
  {'X', '0', '.', '+'}
};

Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, KEYPAD_ROWS, KEYPAD_COLS);

int secao_cliente = 0;
String current = "";

void showSplashScreen() {
  lcd.setCursor(0, 0);
  lcd.print("Banco do Brasil");
  lcd.setCursor(0, 1);
  lcd.print("  Aperte: --> ");
}

void showMenuInicial() {
  lcd.setCursor(0, 0);
  lcd.print(" 1 - ENTRAR");
  lcd.setCursor(0, 1);
  lcd.print(" 2 - CADASTRAR");
}

void showMensagemEncerramento() {
  lcd.print("Secao Encerrada");
  lcd.setCursor(3, 1);
  String message = "Ate Logo!";
  for (char c : message) {
    lcd.print(c);
    delay(50);
  }
  delay(2000);
}

void showMensagem(String msg) {
  for (char c : msg) {
    lcd.print(c);
    delay(50);
  }
  delay(2000);
}

void processInput(char key) {
  if (key == '-' && current == "") {
    current = "-";
  } else if (key == '.' && current.indexOf('.') >= 0) {
    return;
  } else if (strchr("SACE+X", key)) {
    return;
  } else {
    current += key;
  }
  lcd.print(key);
}

void showMenuBanco() {
  lcd.setCursor(0, 0);
  lcd.print("1-Depo");
  lcd.setCursor(0, 1);
  lcd.print("2-Saque");
  lcd.setCursor(7, 0);
  lcd.print("3-Extrato");
  lcd.setCursor(8, 1);
  lcd.print("4-Outros");
}

bool procurarContas(const String& usuario) {
  for (int i = 0; i < contas.size(); ++i) {
    Conta conta = contas.get(i);
    if (conta.usuario == usuario) {
      conta_atual = conta;
      return true;
    }
  }
  return false;
}

void atualizarConta(const String& usuario, float dinheiro) {
  for (int i = 0; i < contas.size(); ++i) {
    Conta conta = contas.get(i);
    if (conta.usuario == usuario) {
       conta.dinheiro = dinheiro;
       contas.remove(i);
       contas.add(conta);
    }
  }
}

void realizarDeposito() {
  lcd.clear();
  showMensagem("Digite o valor!");
  lcd.clear();
  current = "";
  while (true) {
    char key = keypad.getKey();
    if (key) processInput(key);
    if (key == 'E' || key == 'X') {
      lcd.clear();
      showMensagem("Deposito Cancelado!");
      lcd.clear();
      break;
    }
    if (key == 'S') {
      float deposito = current.toFloat();
      if (deposito > 0) {
        conta_atual.dinheiro += deposito;
        atualizarConta(conta_atual.usuario, conta_atual.dinheiro);
        lcd.clear();
        showMensagem("Depositado!");
        digitalWrite(LED_WARNING, HIGH);
        delay(1000);
        digitalWrite(LED_WARNING, LOW);
      } else {
        lcd.clear();
        showMensagem("Erro no Deposito!");
        digitalWrite(LED_ERROR, HIGH);
        delay(1000);
        digitalWrite(LED_ERROR, LOW);
      }
      lcd.clear();
      break;
    }
  }
}

void realizarSaque() {
  if (conta_atual.dinheiro == 0) {
    lcd.clear();
    showMensagem("Sem Dinheiro!");
    digitalWrite(LED_ERROR, HIGH);
    delay(1000);
    digitalWrite(LED_ERROR, LOW);
    lcd.clear();
    return;
  }
  lcd.clear();
  showMensagem("Digite o valor!");
  lcd.clear();
  current = "";
  while (true) {
    char key = keypad.getKey();
    if (key) processInput(key);
    if (key == 'E' || key == 'X') {
      lcd.clear();
      showMensagem("Saque Cancelado!");
      lcd.clear();
      break;
    }
    if (key == 'S') {
      float saque = current.toFloat();
      if (saque <= conta_atual.dinheiro) {
        conta_atual.dinheiro -= saque;
        atualizarConta(conta_atual.usuario, conta_atual.dinheiro);
        lcd.clear();
        showMensagem("Sacado!");
        digitalWrite(LED_SUCCESS, HIGH);
        delay(1000);
        digitalWrite(LED_SUCCESS, LOW);
      } else {
        lcd.clear();
        showMensagem("Erro no Saque!");
        digitalWrite(LED_ERROR, HIGH);
        delay(1000);
        digitalWrite(LED_ERROR, LOW);
      }
      lcd.clear();
      break;
    }
  }
}

void mostrarExtrato() {
  lcd.clear();
  showMensagem("Saldo: R$" + String(conta_atual.dinheiro));
  lcd.clear();
}

void menuBanco() {
  while (true) {
    showMenuBanco();
    char key = keypad.getKey();
    if (key == 'E' || key == 'X') {
      lcd.clear();
      showMensagemEncerramento();
      digitalWrite(LED_ERROR, HIGH);
      delay(1000);
      digitalWrite(LED_ERROR, LOW);
      lcd.clear();
      break;
    }
    if (key == '1') realizarDeposito();
    if (key == '2') realizarSaque();
    if (key == '3') mostrarExtrato();
    if (key == '4') {
      lcd.clear();
      showMensagem("Sem Outros!");
      lcd.clear();
    }
  }
}

void setup() {
  Serial.begin(115200);
  lcd.begin(16, 2);
  pinMode(LED_SUCCESS, OUTPUT);
  pinMode(LED_WARNING, OUTPUT);
  pinMode(LED_ERROR, OUTPUT);
}

void loop() {
  if (secao_cliente == 0) {
    showSplashScreen();
    current = "";
  }
  
  char key = keypad.getKey();
  if (key == '+' && secao_cliente == 0) {
    lcd.clear();
    while (true) {
      showMenuInicial();
      key = keypad.getKey();
      if (key == 'E' || key == 'X') {
        lcd.clear();
        showMensagemEncerramento();
        digitalWrite(LED_ERROR, HIGH);
        delay(1000);
        digitalWrite(LED_ERROR, LOW);
         lcd.clear();
        break;
      }
      if (key == '1') {
        lcd.clear();
        showMensagem("Digite sua Conta!");
        lcd.clear();
        current = "";
        while (true) {
          key = keypad.getKey();
          if (key) processInput(key);
          if (key == 'E' || key == 'X') {
            lcd.clear();
            showMensagemEncerramento();
            digitalWrite(LED_ERROR, HIGH);
            delay(1000);
            digitalWrite(LED_ERROR, LOW);
            break;
          }
          if (key == 'S' || key == '+') {
            lcd.clear();
            if (procurarContas(current)) {
              current = "";
              lcd.clear();
              showMensagem("Digite sua Senha!");
              lcd.clear();
              while (true) {
                key = keypad.getKey();
                if (key) processInput(key);
                if (key == 'E' || key == 'X') {
                  lcd.clear();
                  showMensagemEncerramento();
                  digitalWrite(LED_ERROR, HIGH);
                  delay(1000);
                  digitalWrite(LED_ERROR, LOW);
                   lcd.clear();
                  break;
                }
                if (key == 'S' || key == '+') {
                  if (conta_atual.senha == current) {
                    current = "";
                    lcd.clear();
                    showMensagem("Acesso Liberado!");
                    digitalWrite(LED_SUCCESS, HIGH);
                    delay(1000);
                    digitalWrite(LED_SUCCESS, LOW);
                    lcd.clear();
                    menuBanco();
                    break;
                  } else {
                    lcd.clear();
                    showMensagem("Senha Incorreta!");
                    digitalWrite(LED_ERROR, HIGH);
                    delay(1000);
                    digitalWrite(LED_ERROR, LOW);
                    lcd.clear();
                    break;
                  }
                }
              }
            } else {
              lcd.clear();
              showMensagem("Nao Encontrado!");
              digitalWrite(LED_ERROR, HIGH);
              delay(1000);
              digitalWrite(LED_ERROR, LOW);
              lcd.clear();
              break;
            }
          }
        }
      }

      if (key == '2') {
        lcd.clear();
        showMensagem("Digite sua Conta!");
        lcd.clear();
        current = "";
        while (true) {
          key = keypad.getKey();
          if (key) processInput(key);
          if (key == 'E' || key == 'X') {
            lcd.clear();
            showMensagemEncerramento();
            digitalWrite(LED_ERROR, HIGH);
            delay(1000);
            digitalWrite(LED_ERROR, LOW);
            break;
          }
          if (key == 'S' || key == '+') {
            conta_atual.usuario = current;
            current = "";
            lcd.clear();
            showMensagem("Digite sua Senha!");
            lcd.clear();
            while (true) {
              key = keypad.getKey();
              if (key) processInput(key);
              if (key == 'E' || key == 'X') {
                lcd.clear();
                showMensagemEncerramento();
                digitalWrite(LED_ERROR, HIGH);
                delay(1000);
                digitalWrite(LED_ERROR, LOW);
                break;
              }
              if (key == 'S' || key == '+') {
                conta_atual.senha = current;
                conta_atual.dinheiro = 0.0;
                contas.add(conta_atual);
                lcd.clear();
                showMensagem("Usuario Salvo!");
                digitalWrite(LED_SUCCESS, HIGH);
                delay(1000);
                digitalWrite(LED_SUCCESS, LOW);
                lcd.clear();
                break;
              }
            }
            break;
          }
        }
      }
    }
  }
}
