package com.example.democlalit;

import com.example.democlalit.entity.Credentional;
import com.example.democlalit.entity.Custemer_based;
import com.example.democlalit.entity.Doctor;
import com.example.democlalit.entity.Meet;
import com.example.democlalit.repositories.CustomerRep;
import com.example.democlalit.repositories.DoctorRepo;
import com.example.democlalit.repositories.MeetRep;
import org.springframework.boot.CommandLineRunner;
import org.springframework.boot.SpringApplication;
import org.springframework.boot.autoconfigure.SpringBootApplication;
import org.springframework.context.annotation.Bean;

import java.time.LocalDate;
import java.time.LocalDateTime;
import java.time.ZoneOffset;
import java.util.List;

@SpringBootApplication
public class DemoClalitApplication {

    public static void main(String[] args) {
        SpringApplication.run(DemoClalitApplication.class, args);
    }

    @Bean
    public CommandLineRunner run(CustomerRep customerRep, DoctorRepo doctorRepo, MeetRep meetRep) {
        return args -> {
            System.out.println("▶️ התחלת בדיקות וטעינת נתונים לדוגמה...");

            try {
                meetRep.deleteAll();
                doctorRepo.deleteAll();
                customerRep.deleteAll();

                Custemer_based customer1 = new Custemer_based();
                customer1.setName("יוסי לוי");

                customer1.setCredentional(new Credentional("yossi", "1234"));
                customer1.setGender("MALE");
                customer1.setDate(LocalDate.of(1990, 5, 12));
                customer1 = customerRep.save(customer1);

                Custemer_based customer2 = new Custemer_based();
                customer2.setName("שרה כהן");
                customer2.setCredentional(new Credentional("sara", "5678"));
                customer2.setGender("FEMALE");
                customer2.setDate(LocalDate.of(1985, 8, 20));
                customer2 = customerRep.save(customer2);

                Doctor doctor1 = new Doctor();
                doctor1.setName("ד\"ר כהן");
                doctor1.setCredentional(new Credentional("cohen", "1234"));
                doctor1.setDoctorType(Doctor.DoctorType.SPECIALIST);
                doctor1.setSeniority(15);
                doctor1.setRatings(9);
                doctor1 = doctorRepo.save(doctor1);

                Doctor doctor2 = new Doctor();
                doctor2.setName("ד\"ר לוי");
                doctor2.setCredentional(new Credentional("levi", "abcd"));
                doctor2.setDoctorType(Doctor.DoctorType.FAMILY);
                doctor2.setSeniority(8);
                doctor2.setRatings(7);
                doctor2 = doctorRepo.save(doctor2);

                Doctor doctor3 = new Doctor();
                doctor3.setName("ד\"ר אברהם");
                doctor3.setCredentional(new Credentional("avraham", "efgh"));
                doctor3.setDoctorType(Doctor.DoctorType.OTHER);
                doctor3.setSeniority(5);
                doctor3.setRatings(6);
                doctor3 = doctorRepo.save(doctor3);

                Doctor doctor4 = new Doctor();
                doctor4.setName("ד\"ר גלי");
                doctor4.setCredentional(new Credentional("gali", "gali123"));
                doctor4.setDoctorType(Doctor.DoctorType.SPECIALIST);
                doctor4.setSeniority(10);
                doctor4.setRatings(8);
                doctor4 = doctorRepo.save(doctor4);


                LocalDateTime now = LocalDateTime.now(ZoneOffset.UTC);

                LocalDateTime appointmentTime1 = now.plusDays(1).withHour(10).withMinute(0).withSecond(0).withNano(0);
                if (!meetRep.existsAppointment(doctor1.getId(), appointmentTime1)) {
                    Meet meet1 = new Meet(doctor1, customer1, appointmentTime1);
                    meet1 = meetRep.save(meet1);
                    System.out.println(" תור נקבע: " + meet1.getDateAndTime() + " לרופא 1 (ד\"ר כהן)");
                } else {
                    System.out.println(" תור לרופא 1 בשעה " + appointmentTime1 + " כבר קיים.");
                }

                LocalDateTime appointmentTime2 = now.plusDays(1).withHour(11).withMinute(0).withSecond(0).withNano(0);
                if (!meetRep.existsAppointment(doctor2.getId(), appointmentTime2)) {
                    Meet meet2 = new Meet(doctor2, customer2, appointmentTime2);
                    meet2 = meetRep.save(meet2);
                    System.out.println(" תור נקבע: " + meet2.getDateAndTime() + " לרופא 2 (ד\"ר לוי)");
                } else {
                    System.out.println(" תור לרופא 2 בשעה " + appointmentTime2 + " כבר קיים.");
                }

                LocalDateTime appointmentTime3 = now.plusDays(2).withHour(14).withMinute(30).withSecond(0).withNano(0);
                if (!meetRep.existsAppointment(doctor1.getId(), appointmentTime3)) {
                    Meet meet3 = new Meet(doctor1, customer1, appointmentTime3);
                    meet3 = meetRep.save(meet3);
                    System.out.println(" תור נקבע: " + meet3.getDateAndTime() + " לרופא 1 (ד\"ר כהן)");
                } else {
                    System.out.println(" תור לרופא 1 בשעה " + appointmentTime3 + " כבר קיים.");
                }


                List<Meet> doctor1Meets = meetRep.findByDoctor_IdOrderByDateAndTimeAsc(doctor1.getId());
                System.out.println(" תורים לד\"ר כהן: " + doctor1Meets.size());

                List<Meet> customer1Meets = meetRep.findByCustomer_IdOrderByDateAndTimeAsc(customer1.getId());
                System.out.println(" תורים ליוסי לוי: " + customer1Meets.size());

                System.out.println(" כל הנתונים לדוגמה נטענו בהצלחה.");

            } catch (Exception e) {
                System.err.println(" אירעה שגיאה בטעינת נתונים לדוגמה: " + e.getMessage());
                e.printStackTrace();
            }
        };
    }
}