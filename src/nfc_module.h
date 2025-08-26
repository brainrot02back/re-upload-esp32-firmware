#ifndef NFC_MODULE_H
#define NFC_MODULE_H

void setupNFC();
void scanNFCTag();
void writeNFCTag(const char* text);
void emulateNFCTag();  // experimental

#endif
