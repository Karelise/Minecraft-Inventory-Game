#include "TradingState.h"

TradingState::TradingState(Player* player, ItemHandler* instantiator): State(player){
    this->instantiator = instantiator;
    this->loadLeftButton = true;
    this->loadRightButton = true;
    this->background.load("images/states/villagerState.png");
    this->tradeMoveButtonLeft.load("images/states/villagerTradeButtonLeft.png");
    this->tradeMoveButtonRight.load("images/states/villagerTradeButtonRight.png");
    this-> paymentContainer1 = ItemContainer(133,200); 
    this-> paymentContainer2 = ItemContainer(240,200); 
    this-> itemForSaleContainer = ItemContainer(477,203);
    //vector<int> tradableItems;
    ofImage paymentItem;
    

}

bool TradingState:: canTrade(){return true;}
void TradingState::trade(){
    pair<Item, int> tradeResult = getItemFromTrade(paymentContainer1, paymentContainer2);    
    // If no trade is available, does not modify anything
    if (tradeResult.second == 0) return;
    
    // Adds the item for sale into the itemForSaleContainer if it is empty
    if (itemForSaleContainer.isEmpty() && tradeResult.second>0){
        itemForSaleContainer.setCurrentItem(tradeResult.first);
        itemForSaleContainer.setItemCount(tradeResult.second);
        }
    // Adds the item for sale if it can be stacked to the item already in the itemForSaleContainer
    else if (itemForSaleContainer.getCurrentItem() == tradeResult.first && !itemForSaleContainer.isMaxedAfter(tradeResult.second)){
        itemForSaleContainer.setCurrentItem(tradeResult.first);
        itemForSaleContainer.setItemCount(itemForSaleContainer.getItemCount()+tradeResult.second);
    }
    // The itemForSaleContainer is full or has a different traded item already, do nothing. 
    else return;
    
    // Updates payment containers
    switch(itemForSaleContainer.getCurrentItem().getItemNumber()){
        case 33: // 15 Coal, price: 1 Emerald
        if (!paymentContainer1.isEmpty()){
            if (paymentContainer1.getItemCount()>1){ paymentContainer1.setItemCount(paymentContainer1.getItemCount()-1); }
            else { paymentContainer1.empty(); }
        }
        if (!paymentContainer2.isEmpty()){
            if (paymentContainer2.getItemCount()>1){ paymentContainer2.setItemCount(paymentContainer2.getItemCount()-1); }
            else { paymentContainer2.empty(); }
        }
        break;
        case 35: // Gold Ingot, price: 2 Emeralds
            if (!paymentContainer1.isEmpty()){
                if (paymentContainer1.getItemCount()>2){ paymentContainer1.setItemCount(paymentContainer1.getItemCount()-2); }
                else { paymentContainer1.empty(); }
            }
            if (!paymentContainer2.isEmpty()){
                if (paymentContainer2.getItemCount()>2){ paymentContainer2.setItemCount(paymentContainer2.getItemCount()-2); }
                else { paymentContainer2.empty(); }
            }
            break;
        case 62: // Emeralds, prices: 32 Rotten Flesh / 32 Cooked Chicken / 32 Steak
            if (!paymentContainer1.isEmpty()){
                if (paymentContainer1.getItemCount()>32){ paymentContainer1.setItemCount(paymentContainer1.getItemCount()-32); }
                else { 
                    paymentContainer1.empty(); 
                    }
                }
            if (!paymentContainer2.isEmpty()){if (paymentContainer2.getItemCount()>32){ paymentContainer2.setItemCount(paymentContainer2.getItemCount()-32); }
                else { paymentContainer2.empty(); }
                }
            break;


    }
}

void TradingState::mouseMoved(int x, int y){
    State::mouseMoved(x,y);
    //checks if the mouse entered the trading slots
    this->paymentContainer1.mouseEntered(x,y);
    this->paymentContainer2.mouseEntered(x,y);
    this->itemForSaleContainer.mouseEntered(x,y);
}
void TradingState::mousePressed(int x, int y, int button){
    State::mousePressed(x,y,button);
    //checks if player clicked on trading slots
    if (button == 0) {
        this->paymentContainer1.leftMouseClicked(x,y,this->getPlayer()->getCursorContainer());
        this->paymentContainer2.leftMouseClicked(x,y,this->getPlayer()->getCursorContainer());
        // Only allow interaction if the player's container is empty
        if(this->loadLeftButton)
            if(x > 59 && x < 99 && y > 85 && y < 145) //clicked left button
            {
                this->loadLeftButton = false;
                this->loadRightButton = true;
            }
        if(this->loadRightButton)
            if(x > 591 && x < 631 && y > 85 && y < 145)
            {
                this->loadRightButton = false;
                this->loadLeftButton = true;
            }
        
        if (this->getPlayer()->getCursorContainer().isEmpty())this->itemForSaleContainer.leftMouseClicked(x,y,this->getPlayer()->getCursorContainer());
    }
     if (button == 2) {
        this->paymentContainer1.rightMouseClicked(x,y,this->getPlayer()->getCursorContainer());
        this->paymentContainer2.rightMouseClicked(x,y,this->getPlayer()->getCursorContainer());
        // Only allow interaction with the the player's container is empty
        if (this->getPlayer()->getCursorContainer().isEmpty()){
            this->itemForSaleContainer.rightMouseClicked(x,y,this->getPlayer()->getCursorContainer()); 
        }
    }
    
}
void TradingState::draw(){
    this->background.draw(0,0);
    if(this->loadLeftButton)
        this->tradeMoveButtonLeft.draw(59, 85, 40, 60);
    if(this->loadRightButton)
        this->tradeMoveButtonRight.draw(591, 85, 40, 60);
    this->paymentContainer1.draw();
    this->paymentContainer2.draw();
    this->itemForSaleContainer.draw();
    this->getPlayer()->draw();
}
pair<Item,int> TradingState:: getItemFromTrade(ItemContainer paymentContainer1, ItemContainer paymentContainer2){
    pair<Item, int> tradeResult;
    int itemNum1 = paymentContainer1.getCurrentItem().getItemNumber(); 
    int itemNum2 = paymentContainer2.getCurrentItem().getItemNumber();
    int itemCount1 = paymentContainer1.getItemCount();
    int itemCount2 = paymentContainer2.getItemCount();

    // Initialize the recipie to Item() and 0, indicating that no recipie has yet been found.
    tradeResult.first = Item();
    tradeResult.second = 0;

    // Depeding on the offered item(s), finds the item that can be traded for
    if ((itemNum1==62 && itemCount1 > 1 && paymentContainer2.isEmpty())||(itemNum2==62 && itemCount2 > 1 && paymentContainer1.isEmpty())){
        tradeResult.first = instantiator->getItemFromNumber(35); // 3 Gold Ingots for 2 Emeralds
        tradeResult.second = 3;
    }
    else if ((itemNum1==46 && itemCount1 >= 32 && paymentContainer2.isEmpty())||(itemNum2==46 && itemCount2 >= 10 && paymentContainer1.isEmpty())){
        tradeResult.first = instantiator->getItemFromNumber(62); // 3 Emeralds for 32 steak
        tradeResult.second = 3;
    }
    else if ((itemNum1==44 && itemCount1 >= 32 && paymentContainer2.isEmpty())||(itemNum2==44 && itemCount2 >= 32 && paymentContainer1.isEmpty())){
        tradeResult.first = instantiator->getItemFromNumber(62); // 2 Emeralds for 32 Chicken
        tradeResult.second = 2;
    }
    else if ((itemNum1==47 && itemCount1 >= 32 && paymentContainer2.isEmpty())||(itemNum2==47 && itemCount2 >= 32 && paymentContainer1.isEmpty())){
        tradeResult.first = instantiator->getItemFromNumber(62); // 1 Emerald for 32 Rotten Flesh
        tradeResult.second = 1;
    }
    else if ((itemNum1==62 && itemCount1 >= 1 && itemNum2==2 && itemCount2 >= 1)||(itemNum2==62 && itemCount2 >= 1 && itemNum1==2 && itemCount1 >= 1)){
        tradeResult.first = instantiator->getItemFromNumber(33); // 15 Coal for 1 Emerald and 1 Log
        tradeResult.second = 15;
    }

    return tradeResult;
}