#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <unordered_map>
#include <sstream>
#include <algorithm>


class LibraryItem
{

protected:
    std::string title;
    std::string author;
    int publicationYear;
    int itemID;

public:
    LibraryItem(std::string title, std::string author, int year, int id)
        :title(title),
        author(author),
        publicationYear(year),
        itemID(id)
        {}

    virtual void printDetails() const = 0;

    int getItemID() const 
    { 
        return itemID;
    }

    const std::string getTitle()
    {
        return title;
    }

    const std::string getAuthor()
    {
        return author;
    }

    const unsigned int getPublicationYear()
    {
        return publicationYear;
    }
};


class Book : public LibraryItem
{
    private:
    std::string genre;
    int numPages;

public:
    Book(std::string title, std::string author, int year, int id,
        std::string genre, int pages)
        : LibraryItem(title, author, year, id),
        genre(genre),
        numPages(pages)
        {}

    void printDetails() const override
    {
        std::cout << "Book:: title: " << title << ", author: " << author << ", publicationYear: "
                  << publicationYear << ", itemID: " << itemID << ", genre: " << genre
                  << ", numPages: " << numPages << std::endl;
    }

};


class Magazine: public LibraryItem
{
    private:
    std::string month;
    int issueNumber;

public:
    Magazine(std::string title, std::string author, int year, int id, std::string month_, int issueNumber_) :LibraryItem(title, author, year, id),month(month_), issueNumber(issueNumber_)
        {}

    void printDetails() const override
    {
        std::cout << "Magazine:: title: " << title << ", author: " << author << ", publicationYear: "
                  << publicationYear << ", itemID: " << itemID 
                  << ", issueNumber: " << issueNumber
                  << ", month: " << month << std::endl;
    }
};

class DVD: public LibraryItem
{
    private:
    std::string director;
    int duration;

public:
    DVD(std::string title, std::string author, int year, int id,
        std::string director_, int duration_)
        : LibraryItem(title, author, year, id),
        director(director_),
        duration(duration_)
        {}

    void printDetails() const override
    {
        std::cout << "DVD:: title: " << title << ", author: " << author << ", publicationYear: "
                  << publicationYear << ", itemID: " << itemID
                  << ", duration: " << duration
                  << ", director: " << director << std::endl;
    }

};


class Library 
{
private:
    static Library* instance;

    std::vector<std::unique_ptr<LibraryItem>> libraryItems;
    std::unordered_map<int, LibraryItem*> itemMap;

    Library() {}

public:
    static Library* getInstance()
    {
        if (instance == nullptr)
        {
            instance = new Library();
        }

        return instance;
    }

    void addItem(std::unique_ptr<LibraryItem> item)
    {
        int id = item->getItemID();

        itemMap[id] = item.get();

        libraryItems.push_back(std::move(item));

        std::cout << "Item with id: " << id << " added\n";
    }

    void removeItem(int id)
    {
        libraryItems.erase(std::remove_if(libraryItems.begin(), libraryItems.end(),
            [&](const std::unique_ptr<LibraryItem> &item) { return item->getItemID() == id; }),
            libraryItems.end());
        
        itemMap.erase(id);

        std::cout << "Item with id: " << id << " removed\n";
    }

    void displayDetails()
    {
        for (const auto& item : libraryItems) {
            item->printDetails();
        }
    }

    void searchItemByTitle(const std::string& searchTitle) {
        bool found = false;
        for (const auto& item : libraryItems) {
            if (item->getTitle() == searchTitle) {
                item->printDetails();
                found = true;
            }
        }
        if (!found) {
            std::cout << "No item found with title: " << searchTitle << std::endl;
        }
    }

};

Library* Library::instance = nullptr;




class Dashboard
{
private:
    static Dashboard* instance;
    Library* library;

    Dashboard(): library(Library::getInstance()) {}

public:
    static Dashboard* getInstance()
    {
        if (instance == nullptr)
        {
            instance = new Dashboard();
        }

        return instance;
    }

    void start()
    {
        int nCommands = 0;
        
        std::cin >> nCommands;
        
        std::string line;

        while (nCommands-- >= 0 && std::getline(std::cin, line))
        {
            std::istringstream iss(line);
            std::string command, type, title, author, genre, month, director;

            int year, id, pages, issueNumber, duration;

            iss >> command;

            if (command == "add")
            {
                iss >> type;
                if (type == "Book")
                {
                    iss >> title >> author >> year >> id >> genre >> pages;
                    library->addItem(std::make_unique<Book>(title, author, year, id, genre, pages));
                }
                else if (type == "Magazine")
                {
                    iss >> title >> author >> year >> id >> issueNumber >> month;
                    library->addItem(std::make_unique<Magazine>(title, author, year, id,
                                                                month , issueNumber));
                }
                else
                {
                    iss >> title >> author >> year >> id >> duration >> director;
                    library->addItem(std::make_unique<DVD>(title, author, year, id,
                                                                director , duration));
                }

            }
            else if (command == "remove")
            {
                iss >> id;
                library->removeItem(id);
            }
            else if (command == "display")
            {
                library->displayDetails();
            }
            else if (command == "search")
            {
                std::string title;
                iss >> title;
                library->searchItemByTitle(title);
            }
            else if (command == "exit")
            {
                break;
            }

        }
    }


};


Dashboard* Dashboard::instance = nullptr;


int main() {
    Dashboard* dashboard = Dashboard::getInstance();
    dashboard->start();

    return 0;
}
