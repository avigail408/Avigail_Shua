package com.example.democlalit.repositories;

import com.example.democlalit.entity.Meet;
import org.springframework.data.jpa.repository.JpaRepository;
import org.springframework.data.jpa.repository.Query;
import org.springframework.data.repository.query.Param;

import java.time.LocalDateTime;
import java.util.List;
import java.util.Optional;
import java.time.LocalDate;

public interface MeetRep extends JpaRepository<Meet, Integer> {

    @Query("SELECT m FROM Meet m WHERE m.customer.id = :customerId AND m.dateAndTime > :now ORDER BY m.dateAndTime ASC")
    List<Meet> findFutureMeetsByCustomerId(@Param("customerId") int customerId, @Param("now") LocalDateTime now);

    @Query("SELECT m FROM Meet m WHERE m.dateAndTime BETWEEN :startOfDay AND :endOfDay")
    List<Meet> findMeetsInDate(@Param("startOfDay") LocalDateTime start, @Param("endOfDay") LocalDateTime end);

    @Query("SELECT m FROM Meet m WHERE m.doctor.id = :doctorId AND FUNCTION('DATE', m.dateAndTime) = :date")
    List<Meet> findMeetsByDoctorAndDate(@Param("doctorId") int doctorId, @Param("date") LocalDate date);

    @Query("SELECT m FROM Meet m WHERE m.doctor.id = :doctorId AND m.dateAndTime BETWEEN :start AND :end")
    List<Meet> findByDoctorIdAndDateAndTimeBetween(@Param("doctorId") int doctorId, @Param("start") LocalDateTime start, @Param("end") LocalDateTime end);

    @Query("SELECT CASE WHEN COUNT(m) > 0 THEN true ELSE false END FROM Meet m WHERE m.doctor.id = :doctorId AND m.dateAndTime = :dateTime")
    boolean existsAppointment(@Param("doctorId") int doctorId, @Param("dateTime") LocalDateTime dateTime);

    @Query("SELECT m FROM Meet m WHERE m.doctor.id = :doctorId AND m.dateAndTime = :dateTime")
    Optional<Meet> findAppointment(@Param("doctorId") int doctorId, @Param("dateTime") LocalDateTime dateTime);

    List<Meet> findByCustomer_IdOrderByDateAndTimeAsc(int customerId);

    List<Meet> findByDoctor_IdOrderByDateAndTimeAsc(int doctorId);

    @Query("SELECT m FROM Meet m WHERE m.dateAndTime BETWEEN :start AND :end")
    List<Meet> findByDateAndTimeBetween(@Param("start") LocalDateTime start, @Param("end") LocalDateTime end);
}
