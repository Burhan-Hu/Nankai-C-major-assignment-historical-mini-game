#include "Country.h"
#include "region.h"
#include<QMessageBox>
#include<QAction>
#include<QGraphicsView>
#include<QGraphicsScene>
#include"global.h"
#include<QApplication>
#include<QRandomGenerator>

Country::Country(QString name, const QColor &color,int techpoint)
    : QObject(nullptr),name(name), color(color),tech(techpoint)
{
    dipRelation.resize(34);
    dipRelation.fill(10);
    dipState.resize(34);
    dipState.fill("和平对等");
    techDistribution.resize(5);
    recorderNum.resize(34);
    recorderNum.fill(1);

}
QColor Country::getColor()
{
    return color;
}
QString Country::getName()
{
    return name;
}
void Country::addRegion(Region *region) {
    regions.append(region);
    region->setColor(color);
    regionNum++;
    connect(region, &Region::leftClicked, this, &Country::chooseToPlay);
}
void Country::addNewRegion(Region *region) {
    regions.append(region);
    region->setColor(color);
    region->occupied=false;
    region->setStripeVisibility(false);
    regionNum++;
}

void Country::removeRegion(Region *region) {
    regions.removeAll(region);
}


void Country::setColor(const QColor &newColor) {
    color = newColor;
    for (Region *region : regions) {
        region->setColor(newColor);
    }
}
void Country::updateArmy()
{

    for (Region* region : regions) {
        region->showArmy();
    }
}



QColor Country::getColor() const {
    return color;
}

void Country::updateMoney()
{
    if(money<5*alleconomy())money+=allincome;
}

void Country::chooseToPlay(Region *region)
{
    QMessageBox::StandardButton reply = QMessageBox::question(
        nullptr, "选择开始游戏？", QString("你要选择 %1 开始游戏吗").arg(name),
        QMessageBox::Yes | QMessageBox::No);
    if (reply == QMessageBox::Yes) {
        // 直接调用游戏开始的逻辑
        emit hideChooseCountryWindow(this);
        for (Country* country :countries)
        {
            QList<Region *> regions=country->giveRegions();
            for(Region *region:regions)
            {
                disconnect(region, &Region::leftClicked, country, &Country::chooseToPlay);

            }
        }
    }

}
void Country::addRegionsToScene(QGraphicsScene* scene) {
    for (Region* region : regions) {
        if (!scene) {
            return;
        }
    }

    for (Region* region : regions) {
            if (!region) {
                continue;
            }
        scene->addItem(region);

    }
}

void Country::updateAllIncome()
{
    allincome=0;
    for(Region *region:regions)
    {
        allincome+=region->revenue;
        allincome-=region->regioncost;
        if(region->occupied==false)allincome-=region->army;
    }
    for(Region *region:occupiedRegion)
    {
        if(region->cattlenum!=0)
        {
            allincome-=armycost*(1-0.05*region->cattlenum)*region->army;
        }
        else allincome-=armycost*region->army;
    }
    for(int i=0;i<dipState.size();i++)
    {
        if(dipState[i]=="附庸")
        {
            allincome+=countries[i]->allincome/10;
            countries[i]->money-=countries[i]->allincome/10;
        }

    }

}
double Country::techPercent()
{
    int schoolNum=0;
    for(Region *region:regions)
    {
        schoolNum+=region->schoolnum;
    }
    return tech_percent+schoolNum*0.002;
}

void Country::updateTech()
{
    tech_process+=tech_percent;
    if(tech_process>=1)
    {
        tech_process -=1;
        tech++;
        unusedTech++;
    }
}
void Country::updateAdm()
{
    if(adm+add_adm>500)adm=500;
    else adm+=add_adm;
}

long long Country::allpopulation()
{
    long long allpopulation=0;
    for(Region *region:regions)
    {
        allpopulation+=region->population;
    }
    return allpopulation;
}
long long Country::alleconomy()
{
    long long alleconomy=0;
    for(Region *region:regions)
    {
        alleconomy+=region->economy;
    }
    return alleconomy;
}
double Country::economyPercent()
{
    double Addedeconomy=0;
    double economyPercent=0;
    for(Region *region:regions)
    {
        Addedeconomy+=region->economy*region->economyPercent();
    }
    economyPercent=Addedeconomy/this->alleconomy();
    return economyPercent;
}
double Country::populationPercent()
{
    double Addedpopulation=0;
    double populationPercent=0;
    for(Region *region:regions)
    {
        Addedpopulation+=region->population * region->populationPercent();
    }
    populationPercent=Addedpopulation/this->allpopulation();
    return populationPercent;
}
double Country::comprehension()
{
    double comprehension=0;
    for(Region *region:regions)
    {
        comprehension+=region->economy/5000.0;
        comprehension+=region->population/2000000.0;

    }
    comprehension+=this->tech;
    return comprehension;

}
void Country::populationSliderValueChanged(double value)
{
    for(Region *region:regions)
    {
        region->population_percent=0.001+value;
    }

}
void Country::economySliderValueChanged(double value)
{
    for(Region *region:regions)
    {
        region->economy_percent=0.004+value;
    }

}
void Country::techSliderValueChanged(double value)
{
    tech_percent=0.02+value;
}
QList<Region *> Country::giveRegions()
{
    return this->regions;
}
void Country::updateRegions() {
    for (Region *region : regions) {
        region->updatePopulation();
        region->updateEconomy();
        region->updateRevenue();
        region->updateRegioncost();

    }
}


void Country::AIplayer(int turnNum,Country * playcountry)
{
    if(regions.isEmpty())return;
    //科技点分配机制
    if(this->unusedTech>0&&tech<=80)
    {
        auto minIt = std::min_element(techDistribution.begin(), techDistribution.end());
        int minTech = *minIt;
        int minIndex = std::distance(techDistribution.begin(), minIt);
        this->techDistribution[minIndex]++;
        for(Region*region:this->giveRegions())
        {
            region->population_percent=0.001+techDistribution[0]*0.0001;
            region->economy_percent=0.004+techDistribution[1]*0.0001;
        }
        this->add_adm=50+techDistribution[2];
        this->armycost=2-techDistribution[3]*0.05;
        this->tech_percent=0.02+techDistribution[4]*0.002;
    }
    int dipIndex = countries.indexOf(this); // 使用 indexOf 查找索引


    populationSliderValueChanged(double(allincome/5 *0.01 / (allpopulation()/10000)));
    economySliderValueChanged(double(allincome/5 *0.01 / (alleconomy()/20)));
    techSliderValueChanged(double(allincome/5 *0.01 / (techPercent()*alleconomy())));
    money-=(3*allincome/5);
    QList<Region *> attackRegionList;
    QList<int> attackList;

    int random = QRandomGenerator::global()->bounded(0,6);
    int random2 = QRandomGenerator::global()->bounded(0,70);
    //随机添加建筑机制
    for(int i=0;i< regions.size();i++)
    {
        if(random2==i)
        {
            if(random==0&&money>=7000 *(1 + 0.4 * regions[i]->schoolnum))
            {
                money-=7000 *(1 + 0.4 * regions[i]->schoolnum);
                regions[i]->schoolnum++;
            }
            if(random==1&&money>=7000 *(1 + 0.4 * regions[i]->citynum))
            {
                money-=7000 *(1 + 0.4 * regions[i]->citynum);
                regions[i]->citynum++;
            }
            if(random==2&&money>=7000 *(1 + 0.4 * regions[i]->factorynum))
            {
                money-=7000 *(1 + 0.4 * regions[i]->factorynum);
                regions[i]->factorynum++;
            }
            if(random==3&&money>=7000 *(1 + 0.4 * regions[i]->cattlenum))
            {
                money-=7000 *(1 + 0.4 * regions[i]->cattlenum);
                regions[i]->cattlenum++;
            }
            break;
        }
    }
    //随机宣战机制
    if(random2==random&&random==0&&inWar.isEmpty()&&turnNum<500||random2==random&&inWar.isEmpty()&&turnNum>=500)
    {
        int randomIndex = QRandomGenerator::global()->bounded(giveRegions().size());
        for(Region *adjacentregion:regions[randomIndex]->adjacentRegions)
        {
            if(!regions.contains(adjacentregion))
            {
                for (int n = 0; n < countries.size(); ++n) {
                    Country* warcountry = countries[n];

                    if(warcountry->regions.isEmpty())continue;
                    else if(this!=warcountry&&warcountry->regions.contains(adjacentregion)&&warcountry->inWar.isEmpty()&&recorderNum[n]<=turnNum)
                    {
                        if(warcountry==playcountry)
                        {
                            QMediaPlayer *player = new QMediaPlayer(this);
                            QAudioOutput *audioOutput = new QAudioOutput(this);
                            player->setAudioOutput(audioOutput);
                            audioOutput->setVolume(1.0);
                            player->setSource(QUrl("qrc:/musicBase/start_game_02.wav"));
                            player->play();
                        }
                        this->inWar.append(warcountry);
                        warcountry->inWar.append(this);
                        qDebug()<<this->name<<"宣战"<<warcountry->name<<inWar.size()<<warcountry->inWar.size();
                        tempdipIndex=n;
                        recorderNum[tempdipIndex]=turnNum+10;
                        break;
                    }
                }
                break;
            }
        }

    }


    //自动停战机制
    if(turnNum==recorderNum[tempdipIndex]&&turnNum!=1)
    {
        recorderNum[tempdipIndex]=turnNum+10;

        if(this->inWar.contains(playcountry))
        {
            for (int i=0;i< this->inWar.size();i++)
            {
                if(inWar[i]!=playcountry)
                {
                    for (int j=0;j< this->occupiedRegion.size();j++)
                    {
                        if(inWar[i]->regions.contains(occupiedRegion[j]))
                        {
                            this->addNewRegion(this->occupiedRegion[j]);
                            inWar[i]->removeRegion(occupiedRegion[j]);
                            inWar[i]->regionNum--;
                            // 替换目标元素为最后一个元素
                            Region *temp=this->occupiedRegion[j];
                            this->occupiedRegion[j]=this->occupiedRegion.back();
                            this->occupiedRegion.back()=temp;
                            // 缩小数组大小
                            this->occupiedRegion.pop_back();
                            j--;
                        }
                    }
                    for (int j=0;j< inWar[i]->occupiedRegion.size();j++)
                    {
                        if(this->regions.contains(occupiedRegion[j]))
                        {
                            inWar[i]->addNewRegion(inWar[i]->occupiedRegion[j]);
                            this->removeRegion(occupiedRegion[j]);
                            this->regionNum--;
                            // 替换目标元素为最后一个元素
                            Region *temp=inWar[i]->occupiedRegion[j];
                            inWar[i]->occupiedRegion[j]=inWar[i]->occupiedRegion.back();
                            inWar[i]->occupiedRegion.back()=temp;
                            // 缩小数组大小
                            inWar[i]->occupiedRegion.pop_back();
                            j--;
                        }
                    }
                    inWar[i]->inWar.removeAll(this);
                    this->inWar.removeAll(inWar[i]);

                }
                else
                {
                    recorderNum[tempdipIndex]++;
                }

            }
        }
        else if(this->inWar.size()==1&&inWar[0]->inWar.size()==1)
        {
            for(int i=0 ;i <this->occupiedRegion.size(); i++)
            {
                this->addNewRegion(occupiedRegion[i]);
                inWar[0]->removeRegion(occupiedRegion[i]);
                inWar[0]->regionNum--;
            }
            this->occupiedRegion.clear();
            for(int i=0 ;i <inWar[0]->occupiedRegion.size(); i++)
            {
                inWar[0]->addNewRegion(inWar[0]->occupiedRegion[i]);
                this->removeRegion(inWar[0]->occupiedRegion[i]);
                this->regionNum--;
            }
            inWar[0]->occupiedRegion.clear();
            inWar[0]->inWar.clear();
            this->inWar.clear();
        }
        else if(this->inWar.size()==1&&inWar[0]->inWar.contains(playcountry))
        {
            for(int i=0 ;i <this->occupiedRegion.size(); i++)
            {
                this->addNewRegion(occupiedRegion[i]);
                inWar[0]->removeRegion(occupiedRegion[i]);
            }
            this->occupiedRegion.clear();
            for (int i=0;i< inWar[0]->inWar.size();i++)
            {
                if(inWar[0]->inWar[i]==this)
                {
                    for (int j=0;j< inWar[0]->occupiedRegion.size();j++)
                    {
                        if(this->regions.contains(inWar[0]->occupiedRegion[j]))
                        {
                            inWar[0]->addNewRegion(inWar[0]->occupiedRegion[j]);
                            this->removeRegion(inWar[0]->occupiedRegion[j]);
                            this->regionNum--;
                            // 替换目标元素为最后一个元素
                            Region *temp=inWar[0]->occupiedRegion[j];
                            inWar[0]->occupiedRegion[j]=inWar[0]->occupiedRegion.back();
                            inWar[0]->occupiedRegion.back()=temp;
                            // 缩小数组大小
                            inWar[0]->occupiedRegion.pop_back();
                            j--;
                        }
                    }
                    inWar[i]->inWar.removeAll(this);
                    this->inWar.clear();
                }
            }

        }
        else
        {
            for (int i=0;i< this->inWar.size();i++)
            {
                for (int j=0;j< this->occupiedRegion.size();j++)
                {
                    if(inWar[i]->regions.contains(occupiedRegion[j]))
                    {
                        this->addNewRegion(this->occupiedRegion[j]);
                        inWar[i]->removeRegion(occupiedRegion[j]);
                        inWar[i]->regionNum--;
                        // 替换目标元素为最后一个元素
                        Region *temp=this->occupiedRegion[j];
                        this->occupiedRegion[j]=this->occupiedRegion.back();
                        this->occupiedRegion.back()=temp;
                        // 缩小数组大小
                        this->occupiedRegion.pop_back();
                        j--;
                    }
                }
                for (int j=0;j< inWar[i]->occupiedRegion.size();j++)
                {
                    if(this->regions.contains(occupiedRegion[j]))
                    {
                        inWar[i]->addNewRegion(inWar[i]->occupiedRegion[j]);
                        this->removeRegion(occupiedRegion[j]);
                        this->regionNum--;
                        // 替换目标元素为最后一个元素
                        Region *temp=inWar[i]->occupiedRegion[j];
                        inWar[i]->occupiedRegion[j]=inWar[i]->occupiedRegion.back();
                        inWar[i]->occupiedRegion.back()=temp;
                        // 缩小数组大小
                        inWar[i]->occupiedRegion.pop_back();
                        j--;
                    }
                }
                this->inWar.removeAll(inWar[i]);
                inWar[i]->inWar.removeAll(this);
            }

        }

    }
    //战后解散军队机制
    if(inWar.isEmpty())
    {
        for(Region *region:regions)
        {
            region->population+=region->army;
            region->army=0;
        }
    }
    //从已占领地区出发的作战机制
    if (!this->inWar.isEmpty())
    {
        for (Country *country : inWar)
        {

            for (Region *region : this->occupiedRegion)
            {
                int attack=-1;
                Region *attackRegion=region;
                for (Region *adjacentregion : region->adjacentRegions)
                {
                    if(country->occupiedRegion.contains(adjacentregion)&&this->regions.contains(adjacentregion))
                    {
                        attackRegion=adjacentregion;
                        attack=adjacentregion->army;
                        break;

                    }
                    else if(country->regions.contains(adjacentregion)&&adjacentregion->occupied==false)
                    {
                        if(attack==-1)
                        {
                            attack=adjacentregion->army;
                            attackRegion=adjacentregion;
                        }
                        else if(adjacentregion->army<attack)
                        {
                            attackRegion=adjacentregion;
                            attack=adjacentregion->army;
                        }
                    }

                }
                attackRegionList.append(attackRegion);
                attackList.append(attack);
            }

            for(int i = 0; i < attackRegionList.size(); ++i)
            {
                this->war(occupiedRegion[i],attackRegionList[i],occupiedRegion[i]->army);
                if(attackList[i]!=-1)occupiedRegion[i]->army-=occupiedRegion[i]->army;
            }
            attackRegionList.clear();
            attackList.clear();
        }

        //从自己拥有的地区出发的作战机制

        for (Country *country : inWar) {
            QList<int>index;
            for (Region *region : this->regions)
            {
                if(region->occupied==false)
                {
                    index.append(regions.indexOf(region));
                    int attack=-1;
                    Region *attackRegion=region;
                    for (Region *adjacentregion : region->adjacentRegions)
                    {
                        if(country->occupiedRegion.contains(adjacentregion)&&this->regions.contains(adjacentregion)&&region->occupied==false)
                        {
                            attackRegion=adjacentregion;
                            attack=adjacentregion->army;
                            break;

                        }
                        else if(country->regions.contains(adjacentregion)&&adjacentregion->occupied==false&&region->occupied==false)
                        {
                            if(attack==-1)
                            {
                                attack=adjacentregion->army;
                                attackRegion=adjacentregion;
                            }
                            else if(adjacentregion->army<attack)
                            {
                                attackRegion=adjacentregion;
                                attack=adjacentregion->army;

                            }
                        }
                        else if(this->occupiedRegion.contains(adjacentregion)&&region->occupied==false)
                        {
                            attack=-1;
                            attackRegion=adjacentregion;
                            break;
                        }
                    }

                    attackRegionList.append(attackRegion);
                    attackList.append(attack);
                }

            }

            for(int i = 0; i < attackRegionList.size(); ++i)
            {

                war(regions[index[i]],attackRegionList[i],regions[index[i]]->army);
                if(attackList[i]!=-1)regions[index[i]]->army-=regions[index[i]]->army;
            }
            attackRegionList.clear();
            attackList.clear();
        }
        //征兵机制
        for (Country *country : inWar) {
            for (Region *region : this->regions) {
                if(region->occupied==false)
                {
                    for (Region *adjacentregion : region->adjacentRegions) {
                        if(country->giveRegions().contains(adjacentregion)||country->occupiedRegion.contains(adjacentregion))
                        {
                            if(money>=(region->population*0.0002*(1-(double)hateWar_level/200)*4))
                            {
                                money-=region->population*0.0002*(1-(double)hateWar_level/200)*4;
                                region->army+=region->population*0.0002*(1-(double)hateWar_level/100);
                                region->population-=region->population*0.001;
                                region->economy-=region->economy*0.01;
                            }
                            else
                            {
                                if(money>0)
                                {
                                    region->army+=money/4;
                                    region->population-=(money/4);
                                    region->economy-=(money/(4*region->population*0.0002))*region->economy*0.01;
                                    money=0;
                                }

                            }

                            if(inWar.contains(playcountry))region->armyLabel->setDefaultTextColor(Qt::red);
                            break;
                        }
                    }
                }

            }
        }
    }

}
void Country::war(Region*currentRegion,Region*region,int num)
{
    if(this->regions.contains(region)&&region->occupied==true)
    {
        if(region->army<num/pow(1+0.05,region->cattlenum))
        {
            region->setStripeVisibility(false);
            for (Country *country : inWar) {
                if(country->occupiedRegion.contains(region))
                {
                    for (int i = 0; i <country->occupiedRegion.size();i++ ) \
                    {
                        if (country->occupiedRegion[i] == region)
                        { // 检查是否是需要删除的元素
                            if(country->occupiedRegion.size()==1)country->occupiedRegion.clear();
                            else
                            {
                                // 替换目标元素为最后一个元素
                                Region *temp=country->occupiedRegion[i];
                                country->occupiedRegion[i]=country->occupiedRegion.back();
                                country->occupiedRegion.back()=temp;

                                // 缩小数组大小
                                country->occupiedRegion.pop_back();
                                break;
                            }

                        }
                    }
                }
            }
            region->occupied=false;
            region->population*=0.95;
            region->economy*=0.95;
            region->army=num/pow(1+0.05,region->cattlenum)-region->army;
        }
        else
        {
            region->army-=num/pow(1+0.05,region->cattlenum);
        }
    }
    else if(occupiedRegion.contains(region)&&currentRegion!=region)
    {
        currentRegion->army-=num;
        region->army+=num;
    }
    else if(currentRegion==region)
    {
    }

    else
    {
        if(region->army<num/pow(1+0.05,region->cattlenum))
        {
            region->setStripeVisibility(true);
            occupiedRegion.append(region);
            region->occupied=true;
            region->population*=0.95;
            region->economy*=0.95;
            region->army=num/pow(1+0.05,region->cattlenum)-region->army;
        }
        else
        {
            region->setStripeVisibility(false);
            region->army-=num/pow(1+0.05,region->cattlenum);
        }
    }
}

void Country::updateDipRelation(int num,Country*country)
{
    for (int i = 0; i < countries.size(); ++i)
    {
        if(countries[i]==country&&dipRelation[i]+num<100)
            dipRelation[i]+=num;
        else if(countries[i]==country)
            dipRelation[i]=100;
    }

}
void Country::updateHateWarLevel(int turnNum)
{
    if(this->inWar.isEmpty()&&this->hateWar_level>0)
    {
        if(hateWar_level-2<100)hateWar_level=0;
        else hateWar_level-=2;
    }
    else if(!this->inWar.isEmpty())
    {
        if(hateWar_level+5>100)hateWar_level=100;
        else hateWar_level+=5;
    }

}

void Country::paintOccupiedRegion(QGraphicsScene *scene)
{
    for (Region *region : occupiedRegion) {
        region->setStripeColor(color); // 设置条纹颜色
        region->setStripeVisibility(true); // 显示条纹
    }

}



