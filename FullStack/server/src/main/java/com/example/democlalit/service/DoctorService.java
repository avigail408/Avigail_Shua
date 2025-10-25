package com.example.democlalit.service;

import com.example.democlalit.entity.Doctor;
import com.example.democlalit.entity.Meet;
import com.example.democlalit.repositories.DoctorRepo;
import com.example.democlalit.repositories.MeetRep;
import lombok.RequiredArgsConstructor;
import org.springframework.stereotype.Service;

import java.time.LocalDate;
import java.util.List;
import java.util.stream.Collectors;

@Service
@RequiredArgsConstructor
public class DoctorService {

    private final DoctorRepo doctorRepo;
    private final MeetRep meetRep;

    public Doctor loginAndGetDoctor(String username, String password) {
        return doctorRepo.findAll().stream()
                .filter(d -> d.getCredentional() != null &&
                        username.equals(d.getCredentional().getUsername()) &&
                        password.equals(d.getCredentional().getPassword()))
                .findFirst()
                .orElseThrow(() -> new IllegalArgumentException("שם משתמש או סיסמה שגויים."));
    }

    public List<Meet> getAllMeetsForDoctor(int doctorId) {
        return meetRep.findByDoctor_IdOrderByDateAndTimeAsc(doctorId);
    }

    public List<Meet> getMeetsForDoctorByDate(int doctorId, LocalDate date) {
        return meetRep.findByDoctor_IdOrderByDateAndTimeAsc(doctorId).stream()
                .filter(meet -> meet.getDateAndTime().toLocalDate().equals(date))
                .collect(Collectors.toList());
    }

    public boolean cancelMeet(int meetId, int doctorId) {
        Meet meet = meetRep.findById(meetId)
                .orElseThrow(() -> new IllegalArgumentException("פגישה לא נמצאה"));

        if (meet.getDoctor() == null || meet.getDoctor().getId() != doctorId)
            throw new IllegalArgumentException("אין הרשאה לבטל פגישה זו");

        meetRep.deleteById(meetId);
        return true;
    }
}