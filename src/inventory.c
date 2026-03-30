#include "inventory.h"
#include "game.h"
#include <stdlib.h>
#include "minemath.h"

// Initialize inventory 
int InitInventory(Inventory *inventory, const int size){
  inventory->size = size;
  inventory->count = 0;
  inventory->activeSlot = 0;
  inventory->show = false;
  inventory->slots = (Slot*)malloc(sizeof(Slot) * inventory->size);
 
  // Initialize inventory slots
  for(int i=0;i<inventory->size;i++){
    Slot slot;
    slot.item = NULL;
    slot.quantity = 0;
    slot.itemType = ITEM_NONE;
    inventory->slots[i] = slot;
  }

  ReadyInventory(inventory, FIVESLOTPOSITION, 5);

  if(!inventory->slots) return -1;
  return 1;
}

// Ready the inventory position
void ReadyInventory(Inventory *inventory, Vector2 startposition, const int size){
  Vector2 pos = Vec2Add(startposition, (Vector2){10, 10});
  int count = 0;
  for(int i=0;i<size;i++){
    count++;
    inventory->slots[i].position.x = pos.x;
    inventory->slots[i].position.y = pos.y;
    pos.x += SLOTSIZE + SLOTPADDING;
    if(count == 5){
      count = 0;
      pos.x = startposition.x + SLOTPADDING;
      pos.y += SLOTSIZE + SLOTPADDING;
    }
  }
}

// Draw full inventory
void DrawInventory(Inventory *inventory){
  if(inventory->show){
    DrawRectangleV(PLAYERINVENTORYPOSITION, PLAYERINVENTORYREC, WHITE);
    
    // draw slots / stacks
    for(int i=0;i<inventory->size;i++){
      DrawRectangleV(inventory->slots[i].position, (Vector2){SLOTSIZE, SLOTSIZE}, BLUE);
    } 
  }
}

// draw first five slot of inventory
void DrawFiveSlot(Inventory *inventory){
  DrawRectangleV(FIVESLOTPOSITION, FIVESLOTSIZE, WHITE);
  for(int i=0;i<5;i++){
    // draw slots / stacks
    if(inventory->activeSlot == i)
      DrawRectangleV(inventory->slots[i].position, (Vector2){SLOTSIZE, SLOTSIZE}, RED);
    else
      DrawRectangleV(inventory->slots[i].position, (Vector2){SLOTSIZE, SLOTSIZE}, BLUE);
  }
}

// TODO:
// get the item type of the active item
ItemType GetActiveItemType(Inventory *inventory){
  return inventory->slots[inventory->activeSlot].itemType;
}

// free inventory
void FreeInventory(Inventory *inventory){
  for(int i=0;i<inventory->size;i++){
    if(inventory->slots[i].quantity){ 
      
      // free every items
      for(int j=0;j<inventory->slots[i].quantity;j++){
        // free every type of item
        switch(inventory->slots[i].item[j]->itemType){
          case ITEM_BLOCK:
            free(inventory->slots[i].item[j]->block);
            break;
          case ITEM_WEAPON:
            free(inventory->slots[i].item[j]->weapon);
            break;
          case ITEM_FOOD:
            free(inventory->slots[i].item[j]->food);
            break;
          case ITEM_TOOLS:
            free(inventory->slots[i].item[j]->tool);
            break;
          default:
            break;
        }
        free(inventory->slots[i].item[j]);
      }
      // free the item
      free(inventory->slots[i].item);
    }
  }
  free(inventory->slots);
}

// TODO: Create items in here
Item *CreateItem(ItemType itemType){
  Item *item = (Item*)malloc(sizeof(Item));
  item->itemType = itemType;

  switch(itemType){
    case ITEM_WEAPON:
      break;
    case ITEM_BLOCK:
      break;
    case ITEM_FOOD:
      break;
    case ITEM_TOOLS:
      break;
    default:
      break;
  }

  return item;
}

// NOTE: This is just a temporary (prototype)
Block *CreateBlock(BlockType blockType){
  Block *block = (Block*)malloc(sizeof(Block));
  block->blockType = blockType;
  switch(blockType){
    case BLOCK_ROCK:
      block->life = 3;
      block->color = BROWN;
      break;
    case BLOCK_DIRT:
      block->life = 2;
      block->color = GREEN;
      break;
    case BLOCK_WATER:
      block->life = 1;
      block->color = BLUE;
      break;
    case BLOCK_LAVA:
      block->life = 1;
      block->color = RED;
      break;
    default:  // temporary
      block->life = 2;
      block->color = GREEN;
  }

  return block;
}
