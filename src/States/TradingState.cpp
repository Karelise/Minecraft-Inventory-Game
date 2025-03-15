#include "TradingState.h"
#include "ItemHandler.h"

TradingState::TradingState(Player* player, ItemHandler* instantiator): State(player){
    this->instantiator = instantiator;
    this->loadLeftButton = false;
    this->loadRightButton = true;
    this->background.load("images/states/villagerState.png");
    this->tradeMoveButtonLeft.load("images/states/villagerTradeButtonLeft.png");
    this->tradeMoveButtonRight.load("images/states/villagerTradeButtonRight.png");
    this->villagerSoundEffect.load("audio/villager-complete-trade.mp3");
    this->soundEffect.load("audio/buttonClick.mp3");
    this-> paymentContainer1 = ItemContainer(133,200); 
    this-> paymentContainer2 = ItemContainer(240,200); 
    this-> itemForSaleContainer = ItemContainer(477,203);
    this -> page = 1;
    this -> twoPaymentsNeeded = false;
    this->availableTradeItem = getSpriteFromSheet(17, 12); // Golden Ingot
    this->paymentItem2 =getSpriteFromSheet(2, 19); // Emerald
    this->paymentItem2count = "2";
    this->availableTradeItemcount = "3";

    //vector<int> tradableItems;
    ofImage paymentItem;
    

}

void TradingState::trade(){
    pair<Item, int> tradeResult = getItemFromTrade(paymentContainer1, paymentContainer2);    
    // If no trade is available, does not modify anything
    if (tradeResult.second == 0) return;
    
    this->villagerSoundEffect.play();
    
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
        case 37: // Nether Star, price: 5 rubies 
            if (!paymentContainer1.isEmpty()){
                if (paymentContainer1.getItemCount()>5){ paymentContainer1.setItemCount(paymentContainer1.getItemCount()-5); }
                else { paymentContainer1.empty(); }
            }
            if (!paymentContainer2.isEmpty()){
                if (paymentContainer2.getItemCount()>5){ paymentContainer2.setItemCount(paymentContainer2.getItemCount()-5); }
                else { paymentContainer2.empty(); }
            }
                break;
        case 50:
            if (!paymentContainer1.isEmpty()){
                if (paymentContainer1.getItemCount()>4){ paymentContainer1.setItemCount(paymentContainer1.getItemCount()-4); }
                else { paymentContainer1.empty(); }
            }
            if (!paymentContainer2.isEmpty()){
                if (paymentContainer2.getItemCount()>4){ paymentContainer2.setItemCount(paymentContainer2.getItemCount()-4); }
                else { paymentContainer2.empty(); }
                break;
            }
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
        case 63:
            paymentContainer2.empty();
            paymentContainer1.empty();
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
        
        if(this->loadLeftButton){
            if(x > 59 && x < 99 && y > 85 && y < 145) //clicked left button
            {
                this->page-=1;
                this->soundEffect.play();
            }}
        if(this->loadRightButton){ //Clicked right button
            if(x > 591 && x < 631 && y > 85 && y < 145)
            {
                this->page+=1;
                this->soundEffect.play();
            }
        }
        
        if (this->page == 1){
            this->loadLeftButton = false;
            this->availableTradeItem = getSpriteFromSheet(17, 12); // Golden Ingot
            this->paymentItem2 =getSpriteFromSheet(2, 19); // Emerald
            this->paymentItem2count = "2";
            this->availableTradeItemcount = "3";
        }
        else if (this->page == 2){
            this->loadLeftButton = true;
            this->availableTradeItem = getSpriteFromSheet(2, 19); // Emerald
            this->paymentItem2 = getSpriteFromSheet(15,15); // Steak
            this->paymentItem2count="32";
            this->availableTradeItemcount = "3";
        }
        else if (this->page == 3){
            this->availableTradeItem = getSpriteFromSheet(2, 19); // Displays Emerald
            this->paymentItem2 = getSpriteFromSheet(8,16); // Cooked Chicken
            this->paymentItem2count= "32";
            this->availableTradeItemcount="2";
        }
        else if (this->page == 4){
            this->availableTradeItem = getSpriteFromSheet(2, 19); // Displays Emerald
            this->paymentItem2 = getSpriteFromSheet(0,15); // Rotten Flesh
            this -> twoPaymentsNeeded = false;
            this->paymentItem2count="32";
            this->availableTradeItemcount="1";
        }
        else if (this->page == 5){
            this->availableTradeItem = getSpriteFromSheet(8, 11); // Coal 
            this->paymentItem1 = getSpriteFromSheet(15, 0); // Log
            this->paymentItem2 = getSpriteFromSheet(2, 19); // Emerald
            this -> twoPaymentsNeeded = true;
            this->paymentItem1count = "1";
            this->paymentItem2count = "1";
            this->availableTradeItemcount = "15";
        }
        else if (this->page == 6){
            this->availableTradeItem = getSpriteFromSheet(1, 19); // Nether Star
            this->paymentItem2 = getSpriteFromSheet(9, 18); // Ruby
            this -> twoPaymentsNeeded = false;
            this->paymentItem2count="5";
            this->availableTradeItemcount="1";
        }
        else if (this->page == 7){
            this->availableTradeItem = getSpriteFromSheet(18, 17); // Eye of Ender
            this->paymentItem2 = getSpriteFromSheet(9, 18); // Ruby
            this->loadRightButton = true;
            this -> twoPaymentsNeeded = false;
            this->paymentItem2count="4";
            this->availableTradeItemcount="2";
        }
        else if (this->page == 8){
            this->availableTradeItem = getSpriteFromSheet(9, 18); // Ruby
            this->paymentItem1 = getSpriteFromSheet(2, 19); // Emerald
            this->paymentItem2 = getSpriteFromSheet(2, 19); // Emerald
            this->loadRightButton = false;
            this -> twoPaymentsNeeded = true;
            this->paymentItem1count = "64";
            this->paymentItem2count = "64";
            this->availableTradeItemcount = "1";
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

    // Display of trade recipe 
    if(this->twoPaymentsNeeded){
        paymentItem1.draw(133,80);
        ofDrawBitmapStringHighlight(paymentItem1count,133,80);
    }
    ofDrawBitmapStringHighlight(availableTradeItemcount,477,80);
    this->availableTradeItem.draw(477,80);
    ofDrawBitmapStringHighlight(paymentItem2count,240,80);
    this -> paymentItem2.draw(240,80);


    this->getPlayer()->draw();
}
pair<Item,int> TradingState:: getItemFromTrade(ItemContainer paymentContainer1, ItemContainer paymentContainer2){
    pair<Item, int> tradeResult;
    int itemNum1 = paymentContainer1.getCurrentItem().getItemNumber(); 
    int itemNum2 = paymentContainer2.getCurrentItem().getItemNumber();
    int itemCount1 = paymentContainer1.getItemCount();
    int itemCount2 = paymentContainer2.getItemCount();

    // Checks offered items (does not update container) and determines if  trade can be made
    // Format: 
    // # (item being sold) for # (payment items)
    //
    // Emerald trades 
    // 3 Gold Ingots for 2 Emeralds
    if (((itemNum1==62 && itemCount1 > 1 && paymentContainer2.isEmpty())||(itemNum2==62 && itemCount2 > 1 && paymentContainer1.isEmpty()))&& page == 1){
        tradeResult.first = instantiator->getItemFromNumber(35); 
        tradeResult.second = 3;
    }
    // 3 Emeralds for 32 steak
    else if (((itemNum1==46 && itemCount1 >= 32 && paymentContainer2.isEmpty())||(itemNum2==46 && itemCount2 >= 10 && paymentContainer1.isEmpty()))&& page ==2){
        tradeResult.first = instantiator->getItemFromNumber(62); 
        tradeResult.second = 3;
    }
    // 2 Emeralds for 32 Chicken
    else if (((itemNum1==44 && itemCount1 >= 32 && paymentContainer2.isEmpty())||(itemNum2==44 && itemCount2 >= 32 && paymentContainer1.isEmpty()))&& page == 3){
        tradeResult.first = instantiator->getItemFromNumber(62); 
        tradeResult.second = 2;
    }
    // 1 Emerald for 32 Rotten Flesh
    else if (((itemNum1==47 && itemCount1 >= 32 && paymentContainer2.isEmpty())||(itemNum2==47 && itemCount2 >= 32 && paymentContainer1.isEmpty()))&& page ==4){
        tradeResult.first = instantiator->getItemFromNumber(62); 
        tradeResult.second = 1;
    }
    // 15 Coal for 1 Emerald and 1 Log
    else if (((itemNum1==62 && itemCount1 >= 1 && itemNum2==2 && itemCount2 >= 1)||(itemNum2==62 && itemCount2 >= 1 && itemNum1==2 && itemCount1 >= 1))&& page ==5){
        tradeResult.first = instantiator->getItemFromNumber(33); 
        tradeResult.second = 15;
    }

    // Rubby trades 
    // 1 Nether Star for 5 rubbies
    if(((itemNum1==63 && itemCount1 > 5 && paymentContainer2.isEmpty())||(itemNum2==63 && itemCount2 > 5 && paymentContainer1.isEmpty()))&& page ==6){
        tradeResult.first = instantiator->getItemFromNumber(37);
        tradeResult.second = 1;
    } 
    // 2 Eye of Ender for 4 rubbies
    else if(((itemNum1==63 && itemCount1 > 4 && paymentContainer2.isEmpty())||(itemNum2==63 && itemCount2 > 4 && paymentContainer1.isEmpty()))&& page ==7){
        tradeResult.first = instantiator->getItemFromNumber(50);
        tradeResult.second = 2;
    } 
    // 1 Ruby for 128 Emeralds 
    else if(itemNum1==62 && itemNum2==62 && itemCount1+itemCount2 == 128&& page ==8){
        tradeResult.first = instantiator->getItemFromNumber(63);
        tradeResult.second = 1;
    return tradeResult;
}

    return tradeResult;
}

// Same as the function form itemHandler.h
ofImage TradingState:: getSpriteFromSheet(int col, int row) {
    ofImage sheet;
    sheet.load("images/sprites/sprites.png");
    ofImage sprite;
    sprite.cropFrom(sheet, col * 64, row * 64, 64, 64);
    return sprite;}