// REST domain adapter. The original classes are compiled unchanged.
#include "original/core.h"
#include "original/users.h"
#include "original/rentals.h"
#include "original/payments.h"
#include <memory>
#include <stdexcept>
#include <limits>
#include <vector>
#include <sstream>
#include <cmath>

namespace {
std::string decode(const std::string& s) {
    if(s.size()%2) throw std::runtime_error("Invalid argument encoding");
    std::string out; out.reserve(s.size()/2);
    for(size_t i=0;i<s.size();i+=2) { auto v=s.substr(i,2); if(v.find_first_not_of("0123456789abcdefABCDEF")!=std::string::npos) throw std::runtime_error("Invalid argument encoding"); out.push_back(static_cast<char>(std::stoi(v,nullptr,16))); }
    return out;
}
std::string q(const std::string& s) {
    std::ostringstream o; o<<'"'; for(unsigned char c:s) { switch(c) {case '"':o<<"\\\"";break;case '\\':o<<"\\\\";break;case '\n':o<<"\\n";break;case '\r':o<<"\\r";break;case '\t':o<<"\\t";break;default:if(c<32)o<<"\\u00"<<std::hex<<std::setw(2)<<std::setfill('0')<<int(c)<<std::dec;else o<<c;}} o<<'"';return o.str();
}
int integer(const std::string& s,int min,int max) {size_t n=0;long v=std::stol(s,&n);if(n!=s.size()||v<min||v>max)throw std::runtime_error("Number is outside allowed range");return static_cast<int>(v);}
void count(const std::vector<std::string>& a,size_t n){if(a.size()!=n)throw std::runtime_error("Wrong argument count");}
std::string number(double n){if(!std::isfinite(n))throw std::runtime_error("Invalid numeric result");std::ostringstream o;o<<std::fixed<<std::setprecision(2)<<n;return o.str();}
std::string command(const std::string& op,const std::vector<std::string>& a) {
 if(op=="ping"){count(a,0);return "{\"engine\":\"cpp17\",\"classes\":[\"Price\",\"Item\",\"RentalListing\",\"RentalRequest\",\"Owner\",\"Renter\",\"Payment\",\"PaymentReceipt\",\"Administrator\"]}";}
 if(op=="user") {count(a,3);std::unique_ptr<User> u;if(a[0]=="owner")u=std::make_unique<Owner>(a[1],a[2],"","","unused");else if(a[0]=="renter")u=std::make_unique<Renter>(a[1],a[2],"","","unused");else if(a[0]=="admin")u=std::make_unique<Administrator>(a[1],a[2],"","","unused");else throw std::runtime_error("Unsupported account role");return "{\"id\":"+q(u->getUserId())+",\"name\":"+q(u->getName())+",\"domainRole\":"+q(u->getRole())+"}";}
 if(op=="listing") {count(a,8);int rate=integer(a[6],1,100000),qty=integer(a[7],1,100);Item item(a[3],a[2],a[4]);Owner owner(a[1],"Owner","","","unused");owner.createListing(item.getName(),item.getCategory(),rate,qty);RentalListing listing(a[0],item,owner.getUserId(),Price(rate),a[5],qty);return "{\"id\":"+q(listing.getListingId())+",\"name\":"+q(listing.getItem().getName())+",\"category\":"+q(listing.getItem().getCategory())+",\"description\":"+q(listing.getItem().getDescription())+",\"location\":"+q(listing.getLocation())+",\"rate\":"+number(listing.getPricePerDay().getAmount())+",\"quantity\":"+std::to_string(listing.getAvailableQuantity())+"}";}
 if(op=="edit") {count(a,4);int rate=integer(a[2],1,100000);RentalListing l(a[0],Item("General","Equipment",""),a[1],Price(rate),"",1);l.updatePrice(Price(rate));l.setStatus(a[3]=="1"?"Active":"Deactivated");return "{\"rate\":"+number(l.getPricePerDay().getAmount())+",\"active\":"+(l.getStatus()=="Active"?"true":"false")+"}";}
 if(op=="request"||op=="transition") {count(a,op=="request"?7:9);int days=integer(a[5],1,365),rate=integer(a[6],1,100000);Renter renter(a[1],"Renter","","","unused");RentalRequest r(a[0],renter.getUserId(),a[2],a[3],a[4],days,rate);if(op=="request")renter.recordBooking();else{r.setStatus(a[7]);bool ok=(a[7]=="Pending"&&(a[8]=="Approved"||a[8]=="Rejected"||a[8]=="Cancelled"))||(a[7]=="Approved"&&a[8]=="Cancelled");if(!ok)throw std::runtime_error("Booking state has changed");r.setStatus(a[8]);}return "{\"id\":"+q(r.getRequestId())+",\"days\":"+std::to_string(r.getRentalDays())+",\"rate\":"+number(r.getDailyRate())+",\"total\":"+number(r.getTotalAmount())+",\"status\":"+q(r.getStatus())+"}";}
 if(op=="pay") {count(a,13);int days=integer(a[5],1,365),rate=integer(a[6],1,100000),qty=integer(a[8],1,100);if(a[7]!="Approved"||a[9]!="1")throw std::runtime_error("Booking or inventory is no longer available");RentalRequest r(a[0],a[1],a[2],a[3],a[4],days,rate);r.setStatus(a[7]);RentalListing l(a[2],Item("General","Equipment",""),a[12],Price(rate),"",qty);l.reserveInventorySync(1,a[1]);Payment p(r);MockPaymentGateway mock(true,a[10]);p.execute(&mock,a[11]);const auto receipt=p.generateOfficialReceipt();r.setStatus("Paid");Owner owner(a[12],"Owner","","","unused");owner.addEarnings(receipt.getAmountPaid());return "{\"status\":"+q(r.getStatus())+",\"receiptId\":"+q(receipt.getReceiptId())+",\"transactionId\":"+q(receipt.getTransactionId())+",\"total\":"+number(receipt.getAmountPaid())+",\"remaining\":"+std::to_string(l.getAvailableQuantity())+",\"method\":"+q(receipt.getPaymentMode())+"}";}
 if(op=="moderate") {count(a,5);Administrator admin(a[0],"Administrator","","","unused");RentalListing l(a[1],Item("General","Equipment",""),a[2],Price(integer(a[3],1,100000)),"",1);l.setStatus(a[4]=="1"?"Active":"Deactivated");std::string msg=(l.getStatus()=="Active"?"Reactivated listing ":"Deactivated listing ")+l.getListingId();admin.logAdminAction(msg);return "{\"active\":"+(l.getStatus()=="Active"?std::string("true"):std::string("false"))+",\"audit\":"+q(msg)+"}";}
 if(op=="dispute") {count(a,4);Administrator admin(a[0],"Administrator","","","unused");std::string msg="Resolved dispute "+a[1]+" for booking "+a[2]+": "+a[3];admin.logAdminAction(msg);return "{\"status\":\"Resolved\",\"audit\":"+q(msg)+"}";}
 throw std::runtime_error("Unknown domain command");
}
}
int main(){std::string op,line;std::vector<std::string> args;try{if(!std::getline(std::cin,op))throw std::runtime_error("Missing operation");while(std::getline(std::cin,line)){if(line.size()>40000||args.size()>20)throw std::runtime_error("Request too large");args.push_back(decode(line));}std::ostringstream suppressed;auto* original=std::cout.rdbuf(suppressed.rdbuf());try{auto data=command(op,args);std::cout.rdbuf(original);std::cout<<data<<'\n';}catch(...){std::cout.rdbuf(original);throw;}return 0;}catch(const std::exception& e){std::cout<<"{\"error\":"<<q(e.what())<<"}\n";return 1;}}
