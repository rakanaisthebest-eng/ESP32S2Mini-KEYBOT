#include "USB.h"
#include "USBHIDKeyboard.h"

USBHIDKeyboard Keyboard;

// Helper function to type letters one by one with manual shift and 150ms delay
void typeString(const char* text) {
  for (int i = 0; text[i] != '\0'; i++) {
    char c = text[i];
    
    // Check if the character requires the SHIFT key (Uppercase or special symbols)
    if ((c >= 'A' && c <= 'Z') || c == '!' || c == '"' || c == '%' || 
        c == '(' || c == ')' || c == '{' || c == '}' || c == '?' || c == ':') {
      
      Keyboard.press(KEY_LEFT_SHIFT);
      Keyboard.press(c);
      delay(50); // Small hold delay
      Keyboard.releaseAll();
    } else {
      // Regular lowercase letters, numbers, spaces, dots, and slashes
      Keyboard.press(c);
      delay(50); // Small hold delay
      Keyboard.releaseAll();
    }
    
    // 150 millisecond delay after each individual letter
    delay(150); 
  }
}

void setup() {
  // Initialize the USB HID Keyboard
  Keyboard.begin();
  USB.begin();
  
  // Wait 3 seconds for the computer to recognize the USB device
  delay(3000);

  // 1. Open the Windows Run dialog (Win + R)
  Keyboard.press(KEY_LEFT_GUI);
  Keyboard.press('r');
  delay(100);
  Keyboard.releaseAll();
  delay(500); 

  // 2. Open Notepad to write the script
  typeString("notepad.exe");
  Keyboard.write(KEY_RETURN);
  delay(500); 
  Keyboard.press(KEY_LEFT_CTRL); // Hold down the Control key
  Keyboard.press('n');           // Press the 'n' key
  delay(100);                    // Wait a tiny bit
  Keyboard.releaseAll();  
  delay(500);

  // 3. Write your exact VBS script line by line
  typeString("Set WshShell = WScript.Create");
  typeString("Object(\"WScript.Shell\")");
  Keyboard.write(KEY_RETURN);
  delay(150);

  typeString("do");
  Keyboard.write(KEY_RETURN);
  delay(150);
  
  typeString("WshShell.SendKeys \"Hello! \"");
  Keyboard.write(KEY_RETURN);
  delay(150);
  
  typeString("WshShell.SendKeys \"I am ty");
  typeString("ping this message all by myself. \"");
  Keyboard.write(KEY_RETURN);
  delay(150);
  
  typeString("WshShell.SendKeys");
  typeString(" \"{ENTER}\"");
  Keyboard.write(KEY_RETURN);
  delay(150);
  
  typeString("WshShell.SendKeys ");
  typeString("\"Pretty cool, right?\"");
  Keyboard.write(KEY_RETURN);
  delay(150);
  
  typeString("loop");
  Keyboard.write(KEY_RETURN);
  delay(500);

  // 4. Save the file (Ctrl + S)
  Keyboard.press(KEY_LEFT_CTRL);
  Keyboard.press('s');
  delay(100);
  Keyboard.releaseAll();
  delay(500); 
  
  // 5. Save it in the Temp directory as loop_typer.vbs
  typeString("\"%temp%\\loop_typer.vbs\"");
  Keyboard.write(KEY_RETURN);
  delay(500); 

  // 6. Close the script writer Notepad window (Alt + F4)
  Keyboard.press(KEY_LEFT_GUI);
  Keyboard.press('d');
  delay(100);
  Keyboard.releaseAll();
  delay(500);

  // 7. Open a brand new Notepad for the VBScript to type into
  Keyboard.press(KEY_LEFT_GUI);
  Keyboard.press('r');
  delay(100);
  Keyboard.releaseAll();
  delay(500);

  typeString("notepad.exe");
  Keyboard.write(KEY_RETURN);
  delay(1000); 

  // 8. Open Run dialog one last time to start the VBScript background process
  Keyboard.press(KEY_LEFT_GUI);
  Keyboard.press('r');
  delay(100);
  Keyboard.releaseAll();
  delay(500);

  typeString("wscript.exe \"%temp%\\loop_typer.vbs\"");
  Keyboard.write(KEY_RETURN);
}

void loop() {
  // Left blank so it only runs once per plug-in
}
