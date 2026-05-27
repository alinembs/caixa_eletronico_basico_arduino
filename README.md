# Caixa Eletrônico Básico - Arduino (UNO) com LCD e Teclado Matricial

## Sobre o projeto
Este projeto implementa um **caixa eletrônico básico** utilizando **Arduino Uno**, um **LCD 16x2**, um **teclado matricial 4x4** e **3 LEDs de status**.  
O usuário interage via teclado para:
- **Entrar** (informar conta e senha)
- **Cadastrar** uma nova conta (conta e senha)
- Após login, acessar um menu com **depósito**, **saque** e **consulta de extrato (saldo)**

O estado do sistema é mantido durante a execução, usando uma lista em memória (não persiste após desligar o Arduino).

## Funcionalidades
### Tela inicial
- Mensagem de abertura (“Banco do Brasil”)
- Opções principais:
  - **Entrar**
  - **Cadastrar**

### Cadastro
- Solicita **Conta**
- Solicita **Senha**
- Salva a conta em uma lista interna, inicializando o saldo como **0.0**

### Entrada (Login)
- Solicita **Conta**
- Se a conta existir, solicita **Senha**
- Se a senha estiver correta, libera acesso ao menu bancário

### Menu bancário (após login)
- **Depósito**: adiciona valor ao saldo
- **Saque**: reduz o saldo se houver saldo suficiente
- **Extrato**: exibe o saldo atual
- **Outros**: retorna mensagem “Sem Outros!”

### LEDs de status
- **LED_SUCCESS (pino 10)**: operação OK (ex.: acesso liberado, saque/deposito concluído)
- **LED_WARNING (pino 11)**: aviso/indicação durante depósito
- **LED_ERROR (pino 12)**: erros (ex.: senha incorreta, saque inválido, conta inexistente)

## Interface web
Não há interface web no projeto.  
A interação ocorre 100% via **LCD + Teclado + LEDs**.

## Estrutura do projeto
- `platformio.ini`  
  Configuração do PlatformIO, ambiente `uno` e dependências:
  - `LiquidCrystal` (LCD 16x2)
  - `Keypad` (teclado 4x4)
  - `LinkedList` (armazenamento de contas)

- `src/main.cpp`  
  Lógica completa do “caixa eletrônico”: telas, fluxo de login/cadastro, operações de depósito/saque/extrato e atualização do saldo.

- `diagram.json`  
  Diagrama do circuito e conexões (Wokwi).

- `wokwi.toml`  
  Configuração do projeto/instância no Wokwi (simulação).

## Como configurar e rodar (PlatformIO)

### Pré-requisitos
- Instalar **PlatformIO** (via extensão do VS Code ou CLI)
- Ter o Arduino UNO configurado no ambiente local (porta serial, se for usar hardware real)

### Build
```bash
pio run -e uno
```

### Upload (hardware real)
1. Conectar a placa
2. Descobrir a porta serial (ex.: `/dev/ttyUSB0`)
3. Fazer upload:
```bash
pio run -e uno --target upload
```

### Rodar no Wokwi
Como o projeto possui `wokwi.toml` e `diagram.json`, você pode abrir a simulação no Wokwi (usando o setup do repositório/arquivo de simulação).

## Diagrama da arquitetura (visão de alto nível)

```text
+-------------------+
| Teclado 4x4       |
| (Keypad library)  |
+---------+---------+
          |
          v
+-------------------+        +-------------------+
| main.cpp          |<------>| LCD 16x2          |
|                   |        | (LiquidCrystal)   |
|  - Splash/menus  |        +-------------------+
|  - Cadastro       |
|  - Login          |
|  - Depósito       |
|  - Saque          |
|  - Extrato        |
+---------+---------+
          |
          v
+-------------------+
| Lista de Contas   |
| LinkedList<Conta> |
| (usuario, senha,  |
|  dinheiro/ saldo) |
+---------+---------+
          |
          v
+-------------------+
| LEDs de status    |
| Success/Warning/ |
|  Error            |
+-------------------+
```

## Observações importantes
- Os dados (contas e saldo) **não persistem** quando o Arduino é desligado.
- A navegação e validação dependem exclusivamente das entradas do teclado e das telas desenhadas no LCD.
- A estrutura de contas usa uma **lista em memória** durante a execução.


### 👥 Colaboradores

As seguintes pessoas contribuíram para o desenvolvimento deste projeto:

<table> <tr> <td align="center"> <a href="https://github.com/alinembs"> <img src="https://avatars.githubusercontent.com/alinembs" width="100px;" alt="Foto da Aline Mariana no GitHub"/><br> <sub><b>Aline Mariana Barros Silva</b></sub> </a> </td> </tr> </table>