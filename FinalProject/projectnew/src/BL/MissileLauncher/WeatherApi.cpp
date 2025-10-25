#include "WeatherApi.h"
#include <nlohmann/json.hpp>
#include <curl/curl.h>
#include <iostream>
#include "../../DAL/Globals.h"

using json = nlohmann::json;

template <typename T>
T getJsonValue(const json &jsonData, const std::string &key, const T &defaultValue)
{
    if (jsonData.contains(key))
    {
        try
        {
            return jsonData[key].get<T>();
        }
        catch (...)
        {
            std::cerr << "Error parsing key: " << key << std::endl;
        }
    }
    return defaultValue;
}

WeatherAPI::WeatherAPI(const std::string &apiKey) : apiKey(apiKey) {}

size_t WeatherAPI::WriteCallback(void *contents, size_t size, size_t nmemb, std::string *s)
{
    size_t newLength = size * nmemb;
    try
    {
        s->append((char *)contents, newLength);
    }
    catch (std::bad_alloc &e)
    {
        return 0;
    }
    return newLength;
}

bool WeatherAPI::fetchWeatherData(double latitude, double longitude)
{
    CURL *curl;
    CURLcode res;
    std::string readBuffer;

    curl = curl_easy_init();
    if (curl)
    {
        std::string url = "http://api.openweathermap.org/data/2.5/weather?lat=" + std::to_string(latitude) +
                          "&lon=" + std::to_string(longitude) + "&appid=" + apiKey + "&units=metric";
        curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &readBuffer);
        res = curl_easy_perform(curl);
        curl_easy_cleanup(curl);

        if (res != CURLE_OK)
        {
            std::cerr << "Failed to fetch weather data: " << curl_easy_strerror(res) << std::endl;
            return false;
        }

        try
        {
            auto jsonData = json::parse(readBuffer);

            temperature = getJsonValue<double>(jsonData["main"], "temp", 0.0);
            humidity = getJsonValue<int>(jsonData["main"], "humidity", 0);
            pressure = getJsonValue<double>(jsonData["main"], "pressure", 1013.0);
            windSpeed = getJsonValue<double>(jsonData["wind"], "speed", 0.0);
            windDirection = getJsonValue<int>(jsonData["wind"], "deg", 0);

            return true;
        }
        catch (const std::exception &e)
        {
            std::cerr << "Error parsing JSON: " << e.what() << std::endl;
            return false;
        }
    }
    return false;
}

double WeatherAPI::getTemperature() const
{
    return temperature;
}

int WeatherAPI::getHumidity() const
{
    return humidity;
}


double WeatherAPI::getWindSpeed() const
{
    return windSpeed;
}

int WeatherAPI::getWindDirection() const
{
    return windDirection;
}

double WeatherAPI::getPressure() const
{
    return pressure;
}

double WeatherAPI::calculateAirDensityAtAltitude(double altitude) const
{
    double tempK, pressurePa, lapseRate;

    if (altitude < TROPOSPHERE_MAX)
    {
        lapseRate = -0.0065;
        tempK = (temperature + 273.15) + lapseRate * altitude;
        pressurePa = (pressure * 100.0) * pow(tempK / (temperature + 273.15), -GRAVITY / (lapseRate * R_AIR));
    }
    else if (altitude < LOWER_STRATOSPHERE_MAX)
    {
        tempK = (temperature + 273.15) + lapseRate * TROPOSPHERE_MAX;
        pressurePa = (pressure * 100.0) * exp(-GRAVITY * (altitude - TROPOSPHERE_MAX) / (R_AIR * tempK));
    }
    else if (altitude < MID_STRATOSPHERE_MAX)
    {
        lapseRate = 0.001;
        tempK = (temperature + 273.15) - 0.0065 * TROPOSPHERE_MAX + lapseRate * (altitude - LOWER_STRATOSPHERE_MAX);
        pressurePa = (pressure * 100.0) * pow(tempK / ((temperature + 273.15) - 0.0065 * TROPOSPHERE_MAX), -GRAVITY / (lapseRate * R_AIR));
    }
    else if (altitude < UPPER_STRATOSPHERE_MAX)
    {
        tempK = (temperature + 273.15) + 2.7;
        pressurePa = (pressure * 100.0) * exp(-GRAVITY * (altitude - MID_STRATOSPHERE_MAX) / (R_AIR * tempK));
    }
    else if (altitude < MESOSPHERE_MAX)
    {
        lapseRate = -0.0025;
        tempK = (temperature + 273.15) + 2.7 + lapseRate * (altitude - UPPER_STRATOSPHERE_MAX);
        pressurePa = (pressure * 100.0) * pow(tempK / ((temperature + 273.15) + 2.7), -GRAVITY / (lapseRate * R_AIR));
    }
    else if (altitude <= MESOPAUSE_MAX)
    {
        lapseRate = 0.0028;
        tempK = (temperature + 273.15) - 62.0 + lapseRate * (altitude - MESOSPHERE_MAX);
        pressurePa = (pressure * 100.0) * pow(tempK / ((temperature + 273.15) - 62.0), -GRAVITY / (lapseRate * R_AIR));
    }
    else
    {
        return -1.0; 
    }

    return pressurePa / (R_AIR * tempK);
}
