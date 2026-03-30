#ifndef INVENTORY_H
#define INVENTORY_H

#include "block.h"
#include "raylib.h"
#include "item.h"

typedef struct{
  ItemType itemType;
  Item **item;
  int quantity;
  Vector2 position;
} Slot;

typedef struct{
  Slot *slots;
  int size;           // total size of the slot 
  int count;          // current count of item in slot 
  int activeSlot;     // index number of active slot
  bool show;          // show or hide slot inventory ui
} Inventory;

int InitInventory(Inventory *inventory, const int size);
void UpdateInventory(Inventory *inventory);
void ReadyInventory(Inventory *inventory, Vector2 startposition, const int size);
void DrawInventory(Inventory *inventory);
void DrawFiveSlot(Inventory *inventory);
void FreeInventory(Inventory *inventory);

ItemType GetActiveItemType(Inventory *inventory);

// Creationg of Items
Item *CreateItem(ItemType itemType);
Block *CreateBlock(BlockType blockType);

#endif
