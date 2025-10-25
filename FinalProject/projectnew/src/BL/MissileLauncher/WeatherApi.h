#ifndef WEATHER_API_H
#define WEATHER_API_H

#include <string>

class WeatherAPI {
public:
    WeatherAPI(const std::string& apiKey);
    bool fetchWeatherData(double latitude, double longitude); // קבלת נתוני מזג האוויר לפי קואורדינטות
    double getTemperature() const;
    int getHumidity() const;
    double getWindSpeed() const;
    int getWindDirection() const;
    double getPressure() const;
    double calculateAirDensityAtAltitude(double altitude)const;

private:
    std::string apiKey;
    double temperature; 
    int humidity;       
    double windSpeed;   
    int windDirection;  
    double pressure;    

    static size_t WriteCallback(void* contents, size_t size, size_t nmemb, std::string* s);
};

#endif 