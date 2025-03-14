#pragma once
#include "State.h"

/**
 * @class TradingState
 * @brief Represents the state of the game when the player is interacting with a villager.
 */
class TradingState: public State {
    private:        
        ItemContainer paymentContainer1;
        ItemContainer paymentContainer2;
        ItemContainer itemForSaleContainer;
        vector<int> tradableItems;
        ofImage paymentItem;
        ofImage availableTradeItem;
        ofImage tradeMoveButtonLeft;
        ofImage tradeMoveButtonRight;
        ItemHandler* instantiator;
        bool loadLeftButton;
        bool loadRightButton;

    public:
    /**
    * @brief Constructs a TradingState object with a player and an item handler pointer.
    * @param player Player pointer.
    * @param instantiator Item handler pointer.
    */
    TradingState(Player* player, ItemHandler* instantiator);

    bool canTrade();
    void trade();

    void mouseMoved(int x, int y);
    void mousePressed(int x, int y, int button);
    void draw();
    void update(){};
    void keyPressed(int key) { if (key == 'T' || key == 't') trade(); };

    pair<Item,int> getItemFromTrade(ItemContainer paymentContainer1, ItemContainer paymentContainer2);
};