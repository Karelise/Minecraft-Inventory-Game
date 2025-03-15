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
        ofImage paymentItem1;
        ofImage paymentItem2;
        ofImage availableTradeItem;
        ofImage tradeMoveButtonLeft;
        ofImage tradeMoveButtonRight;
        ofSoundPlayer villagerSoundEffect;
        ofSoundPlayer soundEffect;
        ItemHandler* instantiator;
        int page;
        string paymentItem1count;
        string paymentItem2count;
        string availableTradeItemcount;
        bool loadLeftButton;
        bool loadRightButton;
        bool twoPaymentsNeeded;

    public:
    /**
    * @brief Constructs a TradingState object with a player and an item handler pointer.
    * @param player Player pointer.
    * @param instantiator Item handler pointer.
    */
    TradingState(Player* player, ItemHandler* instantiator);

    void trade();

    void mouseMoved(int x, int y);
    void mousePressed(int x, int y, int button);
    void draw();
    void update(){};
    void keyPressed(int key) { if (key == 'T' || key == 't') trade(); };

    ofImage getSpriteFromSheet(int col, int row);

    pair<Item,int> getItemFromTrade(ItemContainer paymentContainer1, ItemContainer paymentContainer2);
};
