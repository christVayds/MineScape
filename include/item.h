#ifndef ITEM_H
#define ITEM_H

#include "block.h"

// ITEM KIND
typedef enum{
  ITEM_NONE,
  ITEM_BLOCK,
  ITEM_WEAPON,
  ITEM_FOOD,
  ITEM_TOOLS
} ItemType;

// WEAPON KIND
typedef enum{
  WEAPON_GUN,
  WEAPON_LASER,
  WEAPON_MISSILE,
  WEAPON_BOMB,
  WEAPON_TNT
} WeaponType;

// FOOD KIND 
typedef enum{
  FOOD_CLASSIC
} FoodType;

// TOOLS TYPE 
typedef enum{
  TOOL_PICKAXE,
  TOOL_HAMMER
} ToolType;

// WEAPON 
typedef struct{
  WeaponType weaponType;
  float power;
  float subMana;
  float coolDown;
} Weapon;

// FOOD / ENERGY
typedef struct{
  FoodType foodType;
  float addEnergy;
  float addMana;
} Food;

// TOOLS
typedef struct{
  ToolType toolType;
  float power;
  float subMana;
} Tool;

typedef struct{
  ItemType itemType;
  union{
    Block *block;
    Weapon *weapon;
    Food *food;
    Tool *tool;
  };
} Item;

#endif
