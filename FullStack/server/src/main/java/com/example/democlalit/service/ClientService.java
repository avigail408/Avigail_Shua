package com.example.democlalit.service;

import com.example.democlalit.entity.Custemer_based;
import com.example.democlalit.entity.Doctor;
import com.example.democlalit.entity.Doctor.DoctorType;
import com.example.democlalit.entity.Meet;
import com.example.democlalit.repositories.CustomerRep;
import com.example.democlalit.repositories.DoctorRepo;
import com.example.democlalit.repositories.MeetRep;
import lombok.RequiredArgsConstructor;
import org.springframework.stereotype.Service;

import java.time.LocalDate;
import java.time.LocalDateTime;
import java.util.List;
import java.util.Optional;
import java.util.stream.Collectors;

@Service
@RequiredArgsConstructor
public class ClientService {

    private final CustomerRep customerRep;
    private final MeetRep meetRep;
    private final DoctorRepo doctorRepo;

    public Custemer_based loginAndGetCustomer(String username, String password) {
        return customerRep.findAll().stream()
                .filter(c -> c.getCredentional() != null &&
                        username.equals(c.getCredentional().getUsername()) &&
                        password.equals(c.getCredentional().getPassword()))
                .findFirst()
                .orElseThrow(() -> new IllegalArgumentException("שם משתמש או סיסמה שגויים."));
    }

    public List<Doctor> searchDoctors(String name, DoctorType doctorType, Integer minSeniority, Integer minRating, LocalDateTime availableDateTime) {
        return doctorRepo.searchDoctors(name, doctorType, minSeniority, minRating, availableDateTime);
    }

    public Meet bookAppointment(int customerId, int doctorId, LocalDateTime dateTime) {
        Custemer_based customer = customerRep.findById(customerId)
                .orElseThrow(() -> new IllegalArgumentException("לקוח לא נמצא"));
        Doctor doctor = doctorRepo.findById(doctorId)
                .orElseThrow(() -> new IllegalArgumentException("רופא לא נמצא"));

        Optional<Meet> existingMeet =meetRep.findAppointment(doctorId, dateTime);
        if (existingMeet.isPresent()) {
            throw new IllegalArgumentException("התור תפוס. הרופא אינו זמין בזמן זה.");
        }

        Meet newMeet = new Meet(doctor, customer, dateTime);

        return meetRep.save(newMeet);
    }

    public boolean cancelCustomerMeet(int meetId, int customerId) {
        Meet meet = meetRep.findById(meetId)
                .orElseThrow(() -> new IllegalArgumentException("פגישה לא נמצאה"));

        if (meet.getCustomer() == null || meet.getCustomer().getId() != customerId)
            throw new IllegalArgumentException("אין הרשאה לבטל פגישה זו");

        meetRep.deleteById(meetId);
        return true;
    }

    public List<Meet> getAllMeetsForCustomer(int customerId) {
        return meetRep.findByCustomer_IdOrderByDateAndTimeAsc(customerId);
    }

    public List<Meet> getMeetsForCustomerByDate(int customerId, LocalDate date) {
        return meetRep.findByCustomer_IdOrderByDateAndTimeAsc(customerId).stream()
                .filter(meet -> meet.getDateAndTime().toLocalDate().equals(date))
                .collect(Collectors.toList());
    }
}