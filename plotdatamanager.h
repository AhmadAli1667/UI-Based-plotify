#ifndef PLOTDATAMANAGER_H
#define PLOTDATAMANAGER_H

#include <QString>
#include <QVector>
#include <QStringList>

/// Structure to store comprehensive plot information
/// This struct holds all details about a property listing
struct PlotInfo {
    // Basic Identification
    QString plotId;              ///< Unique plot reference number (e.g., "PKR-001-2026")
    long long sellerPrice;       ///< Sale price in Pakistani Rupees (PKR)
    QString phone;               ///< Seller contact phone number
    
    // Physical Properties
    double sizeOfPlot;           ///< Size in marla units (1 marla = 225 sq yards)
    int typeOfPlot;              ///< 1 = Residential, 2 = Commercial, 3 = Mixed Use
    int bedrooms;                ///< Number of bedrooms (0 for commercial)
    int bathrooms;               ///< Number of bathrooms
    
    // Location & Description
    QString address;             ///< Full street address of the property
    QString landmark;            ///< Nearby landmark for easy identification
    QString developerName;       ///< Builder/developer name (if applicable)
    
    // Amenities & Features
    QString amenities;           ///< Comma-separated list of amenities (e.g., "Gas, Water, Electricity")
    
    // Status & Metadata
    bool available;              ///< true = Listed and available, false = Booked/Sold
    int yearListed;              ///< Year when property was listed
};

/// PlotDataManager - Central data management system
/// Handles all plot data, file I/O, and business logic
/// This class manages 50 cities with up to 100 plots each
class PlotDataManager {
public:
    /// Constructor - initializes empty plot array
    PlotDataManager();
    
    /// File Operations
    /// These methods handle persistence of plot data to disk
    void loadAllPlots();    ///< Load plots from plots_db.txt on startup
    void saveAllPlots();    ///< Save all plots to plots_db.txt after changes
    
    /// Plot Management
    /// Add, book, and modify plot listings
    int addSellingPlot(int cityIndex, const PlotInfo &plot);  ///< Add new plot for sale
    bool bookPlot(int cityIndex, int plotIndex);               ///< Mark plot as sold
    
    /// Query Operations
    /// Retrieve plot data without modifying it
    QVector<PlotInfo> getPlotsInCity(int cityIndex);           ///< Get all available plots in a city
    PlotInfo getPlotDetails(int cityIndex, int plotIndex);     ///< Get specific plot details
    int getPlotCountInCity(int cityIndex) const;               ///< Get total plots in city
    bool isPlotAvailable(int cityIndex, int plotIndex) const;  ///< Check if plot is available
    
    /// City Management
    /// Constants and methods for managing 50 Pakistani cities
    static const int NUM_CITIES = 50;  ///< Total number of cities (expanded to 50 major Pakistani cities)
    static QString getCityName(int cityIndex);     ///< Get city name by index
    static QStringList getAllCityNames();          ///< Get all 50 city names
    
    /// Utility Functions
    /// Helper methods for conversions and calculations
    static double convertToMarla(double size, char unit);  ///< Convert Kanal to Marla (1 Kanal = 20 Marla)
    
    /// Criteria Matching & Booking
    /// Core business logic for finding and booking plots
    int findMatchingPlots(int cityIndex, long long maxPrice, int typeRequired, double sizeRequired);
    /// Find plots matching buyer criteria (price, type, size)
    bool confirmBooking(int cityIndex, int plotIndex);  ///< Finalize booking and mark plot as sold
    
private:
    /// File Constants
    static const QString DATABASE_FILE;  ///< Database filename (plots_db.txt)
    
    /// City Data - Array of 50 major Pakistani cities
    /// Covers all major metropolitan and secondary cities
    static const QString CITY_NAMES[NUM_CITIES];
    
    /// In-Memory Plot Storage
    /// 2D array: 50 cities × 100 plots per city (5000 max plots total)
    PlotInfo plots[NUM_CITIES][100];
    
    /// Plot Count Tracker
    /// Tracks actual number of plots in each city (max 100 per city)
    int plotCounts[NUM_CITIES];
    
    /// Synthetic Data Generator
    /// Creates sample plots for demonstration (private helper)
    void generateSyntheticData();
    
    /// Utility - Check if database file exists
    bool databaseFileExists() const;
};

#endif // PLOTDATAMANAGER_H
