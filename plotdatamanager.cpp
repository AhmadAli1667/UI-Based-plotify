#include "plotdatamanager.h"
#include <QFile>
#include <QTextStream>
#include <QDebug>

/// Database file constant - stores all plot data persistently
const QString PlotDataManager::DATABASE_FILE = "plots_db.txt";

/// 50 Major Pakistani Cities
/// This array includes capital cities, major metropolitan areas, and important secondary cities
/// Coverage: All provinces of Pakistan
const QString PlotDataManager::CITY_NAMES[NUM_CITIES] = {
    "Islamabad", "Rawalpindi", "Lahore", "Karachi", "Sargodha",
    "Abottabad", "Multan", "Faisalabad", "Peshawar", "Quetta",
    "Sialkot", "Gujranwala", "Hyderabad", "Sukkur", "Bahawalpur",
    "Jhelum", "Murree", "Mardan", "Gujrat", "Larkana",
    "Jhang", "Khanewal", "Okara", "Sheikhupura", "Hafizabad",
    "Mandi Bahauddin", "Chakwal", "Attock", "Kohat", "Bannu",
    "Dera Ismail Khan", "Lakki Marwat", "Nowshera", "Mingora", "Timergara",
    "Sadiqabad", "Rahim Yar Khan", "Bahawalnagar", "Muzaffargarh", "Vehari",
    "Kasur", "Shujabad", "Mirpur", "Gilgit", "Skardu",
    "Hunza", "Chitral", "Dir", "Swat", "Buner",
    "Jacobabad", "Shikarpur", "Moro", "Dadu", "Narowal"
};

/// Constructor - Initialize plot management system
PlotDataManager::PlotDataManager() {
    for (int i = 0; i < NUM_CITIES; i++) {
        plotCounts[i] = 0;
    }
}

/// Generate realistic synthetic sample data for 50 cities
void PlotDataManager::generateSyntheticData() {
    // Amenities options for variety
    const QString amenitiesOptions[] = {
        "Gas, Water, Electricity, Internet",
        "Gas, Water, Electricity, Paved Road",
        "Water, Electricity, Gated Community",
        "Gas, Electricity, 24/7 Security",
        "All Utilities, Swimming Pool",
        "Gas, Water, Electricity, Park",
        "Electricity, School Nearby",
        "Gas, Water, Shopping Center Nearby"
    };
    
    // Landmarks for property identification
    const QString landmarkOptions[] = {
        "Near Main Market", "Close to Hospital", "Adjacent School",
        "Shopping Mall Nearby", "Park & Garden Area", "Lake View",
        "Main Road Access", "Business District"
    };
    
    // Popular Pakistani developers
    const QString developerOptions[] = {
        "DHA Projects", "Bahria Town", "Jazz City", "Civil Society",
        "Kingdom Valley", "Al-Noor Estate", "Lahore Farms", "Pride City",
        "Maple Leaf", "Valencia", "Overseas Cooperative", "Eden Garden"
    };
    
    // Generate 3 sample plots per city
    for (int cityIdx = 0; cityIdx < NUM_CITIES; cityIdx++) {
        // Residential Plot 1 - Medium size family home
        PlotInfo res1;
        res1.plotId = QString("RES-") + QString::number(cityIdx + 1).rightJustified(3, '0') + "-001";
        res1.sellerPrice = 3000000 + (cityIdx * 100000);
        res1.phone = "+92300" + QString::number(100000 + cityIdx).right(6);
        res1.sizeOfPlot = 5.0 + (cityIdx % 5);
        res1.typeOfPlot = 1;  // Residential
        res1.bedrooms = 3 + (cityIdx % 3);
        res1.bathrooms = 2 + (cityIdx % 2);
        res1.address = "Block " + QChar('A' + (cityIdx % 26)) + ", Plot #" + QString::number(100 + cityIdx) + 
                       ", " + CITY_NAMES[cityIdx] + ", Pakistan";
        res1.landmark = landmarkOptions[cityIdx % 8];
        res1.developerName = developerOptions[cityIdx % 12];
        res1.amenities = amenitiesOptions[cityIdx % 8];
        res1.available = true;
        res1.yearListed = 2024;
        plots[cityIdx][plotCounts[cityIdx]++] = res1;
        
        // Residential Plot 2 - Larger home
        PlotInfo res2;
        res2.plotId = QString("RES-") + QString::number(cityIdx + 1).rightJustified(3, '0') + "-002";
        res2.sellerPrice = 4500000 + (cityIdx * 120000);
        res2.phone = "+92301" + QString::number(100000 + cityIdx).right(6);
        res2.sizeOfPlot = 7.5 + (cityIdx % 7);
        res2.typeOfPlot = 1;  // Residential
        res2.bedrooms = 4 + (cityIdx % 3);
        res2.bathrooms = 3 + (cityIdx % 2);
        res2.address = "Premium Block, Plot #" + QString::number(200 + cityIdx) + ", " + CITY_NAMES[cityIdx] + ", Pakistan";
        res2.landmark = landmarkOptions[(cityIdx + 1) % 8];
        res2.developerName = developerOptions[(cityIdx + 1) % 12];
        res2.amenities = amenitiesOptions[(cityIdx + 1) % 8];
        res2.available = true;
        res2.yearListed = 2025;
        if (plotCounts[cityIdx] < 100) plots[cityIdx][plotCounts[cityIdx]++] = res2;
        
        // Commercial Plot - For business use
        PlotInfo comm;
        comm.plotId = QString("COM-") + QString::number(cityIdx + 1).rightJustified(3, '0') + "-001";
        comm.sellerPrice = 5000000 + (cityIdx * 150000);
        comm.phone = "+92302" + QString::number(100000 + cityIdx).right(6);
        comm.sizeOfPlot = 10.0 + (cityIdx % 10);
        comm.typeOfPlot = 2;  // Commercial
        comm.bedrooms = 0;  // Not applicable for commercial
        comm.bathrooms = 2;
        comm.address = "Commercial Zone " + QChar('A' + (cityIdx % 26)) + ", Plot #" + 
                       QString::number(50 + cityIdx) + ", " + CITY_NAMES[cityIdx] + ", Pakistan";
        comm.landmark = landmarkOptions[(cityIdx + 2) % 8];
        comm.developerName = developerOptions[(cityIdx + 2) % 12];
        comm.amenities = "Business Utilities, Parking, Security, Loading Dock";
        comm.available = true;
        comm.yearListed = 2025;
        
        if (plotCounts[cityIdx] < 100) plots[cityIdx][plotCounts[cityIdx]++] = comm;
    }
}

/// Check if database file exists
bool PlotDataManager::databaseFileExists() const {
    QFile file(DATABASE_FILE);
    return file.exists();
}

/// Load plots from database file or generate synthetic data
void PlotDataManager::loadAllPlots() {
    QFile file(DATABASE_FILE);
    
    // Generate synthetic data if database doesn't exist
    if (!file.exists()) {
        qWarning() << "Database file not found. Generating synthetic sample data...";
        generateSyntheticData();
        saveAllPlots();
        return;
    }
    
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qWarning() << "Could not open database file for reading";
        generateSyntheticData();
        return;
    }
    
    QTextStream in(&file);
    int city;
    
    while (!in.atEnd()) {
        PlotInfo temp;
        QString line = in.readLine();
        if (line.isEmpty()) continue;
        
        QStringList parts = line.split(" ", Qt::SkipEmptyParts);
        if (parts.size() < 6) continue;
        
        city = parts[0].toInt();
        if (city < 0 || city >= NUM_CITIES) continue;
        
        temp.sellerPrice = parts[1].toLongLong();
        temp.phone = parts[2];
        temp.sizeOfPlot = parts[3].toDouble();
        temp.typeOfPlot = parts[4].toInt();
        temp.available = (parts[5].toInt() != 0);
        
        // Default values for new fields
        temp.bedrooms = (temp.typeOfPlot == 1) ? 3 : 0;
        temp.bathrooms = 2;
        temp.yearListed = 2025;
        temp.plotId = QString("PLOT-") + QString::number(city) + "-" + QString::number(plotCounts[city]);
        
        // Extract address from quoted section
        int quoteStart = line.indexOf('"');
        int quoteEnd = line.lastIndexOf('"');
        if (quoteStart != -1 && quoteEnd != -1 && quoteStart < quoteEnd) {
            temp.address = line.mid(quoteStart + 1, quoteEnd - quoteStart - 1);
        } else {
            temp.address = "Plot in " + CITY_NAMES[city];
        }
        
        temp.landmark = "Central Location";
        temp.developerName = "Independent";
        temp.amenities = "Basic Utilities";
        
        plots[city][plotCounts[city]] = temp;
        plotCounts[city]++;
        if (plotCounts[city] >= 100) break;
    }
    file.close();
    qDebug() << "Successfully loaded plots from database";
}

/// Save all plots to database file
void PlotDataManager::saveAllPlots() {
    QFile file(DATABASE_FILE);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        qWarning() << "Could not open database file for writing";
        return;
    }
    
    QTextStream out(&file);
    for (int city = 0; city < NUM_CITIES; city++) {
        for (int i = 0; i < plotCounts[city]; i++) {
            out << city << " "
                << plots[city][i].sellerPrice << " "
                << plots[city][i].phone << " "
                << plots[city][i].sizeOfPlot << " "
                << plots[city][i].typeOfPlot << " "
                << (plots[city][i].available ? 1 : 0) << " "
                << "\"" << plots[city][i].address << "\"\n";
        }
    }
    file.close();
    qDebug() << "Plots saved successfully";
}

/// Add a new plot for sale
int PlotDataManager::addSellingPlot(int cityIndex, const PlotInfo &plot) {
    if (cityIndex < 0 || cityIndex >= NUM_CITIES) return 1;
    if (plotCounts[cityIndex] >= 100) return 1;
    
    plots[cityIndex][plotCounts[cityIndex]] = plot;
    plotCounts[cityIndex]++;
    saveAllPlots();
    return 0;
}

/// Mark a plot as booked/sold
bool PlotDataManager::bookPlot(int cityIndex, int plotIndex) {
    if (cityIndex < 0 || cityIndex >= NUM_CITIES) return false;
    if (plotIndex < 0 || plotIndex >= plotCounts[cityIndex]) return false;
    if (!plots[cityIndex][plotIndex].available) return false;
    
    plots[cityIndex][plotIndex].available = false;
    saveAllPlots();
    return true;
}

/// Get all available plots in a city
QVector<PlotInfo> PlotDataManager::getPlotsInCity(int cityIndex) {
    QVector<PlotInfo> result;
    if (cityIndex < 0 || cityIndex >= NUM_CITIES) return result;
    
    for (int i = 0; i < plotCounts[cityIndex]; i++) {
        if (plots[cityIndex][i].available) {
            result.append(plots[cityIndex][i]);
        }
    }
    return result;
}

/// Get details of a specific plot
PlotInfo PlotDataManager::getPlotDetails(int cityIndex, int plotIndex) {
    PlotInfo empty;
    empty.sellerPrice = 0;
    empty.sizeOfPlot = 0;
    empty.typeOfPlot = 0;
    empty.available = false;
    empty.phone = "";
    empty.address = "";
    empty.plotId = "";
    empty.landmark = "";
    empty.developerName = "";
    empty.amenities = "";
    empty.bedrooms = 0;
    empty.bathrooms = 0;
    empty.yearListed = 0;
    
    if (cityIndex < 0 || cityIndex >= NUM_CITIES) return empty;
    if (plotIndex < 0 || plotIndex >= plotCounts[cityIndex]) return empty;
    
    return plots[cityIndex][plotIndex];
}

/// Get total plot count in a city
int PlotDataManager::getPlotCountInCity(int cityIndex) const {
    if (cityIndex < 0 || cityIndex >= NUM_CITIES) return 0;
    return plotCounts[cityIndex];
}

/// Check if a plot is available
bool PlotDataManager::isPlotAvailable(int cityIndex, int plotIndex) const {
    if (cityIndex < 0 || cityIndex >= NUM_CITIES) return false;
    if (plotIndex < 0 || plotIndex >= plotCounts[cityIndex]) return false;
    return plots[cityIndex][plotIndex].available;
}

/// Get city name by index
QString PlotDataManager::getCityName(int cityIndex) {
    if (cityIndex < 0 || cityIndex >= NUM_CITIES) return "";
    return CITY_NAMES[cityIndex];
}

/// Get all city names
QStringList PlotDataManager::getAllCityNames() {
    QStringList names;
    for (int i = 0; i < NUM_CITIES; i++) {
        names.append(CITY_NAMES[i]);
    }
    return names;
}

/// Convert Kanal to Marla (1 Kanal = 20 Marla)
double PlotDataManager::convertToMarla(double size, char unit) {
    if (unit == 'k' || unit == 'K') {
        return size * 20;
    }
    return size;
}

/// Find plots matching buyer criteria
int PlotDataManager::findMatchingPlots(int cityIndex, long long maxPrice, int typeRequired, double sizeRequired) {
    if (cityIndex < 0 || cityIndex >= NUM_CITIES) return 0;
    
    int matchCount = 0;
    for (int i = 0; i < plotCounts[cityIndex]; i++) {
        if (!plots[cityIndex][i].available) continue;
        
        // Price matching: budget >= asking OR within 50K
        long priceDiff = plots[cityIndex][i].sellerPrice - maxPrice;
        bool priceOk = (maxPrice >= plots[cityIndex][i].sellerPrice) || (priceDiff < 50000);
        
        // Type must match exactly
        bool typeOk = (typeRequired == plots[cityIndex][i].typeOfPlot);
        
        // Size must be adequate
        bool sizeOk = (sizeRequired <= plots[cityIndex][i].sizeOfPlot);
        
        if (priceOk && typeOk && sizeOk) {
            matchCount++;
        }
    }
    return matchCount;
}

/// Confirm and finalize a booking
bool PlotDataManager::confirmBooking(int cityIndex, int plotIndex) {
    if (cityIndex < 0 || cityIndex >= NUM_CITIES) return false;
    if (plotIndex < 0 || plotIndex >= plotCounts[cityIndex]) return false;
    if (!plots[cityIndex][plotIndex].available) return false;
    
    plots[cityIndex][plotIndex].available = false;
    saveAllPlots();
    return true;
}
